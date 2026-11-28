#include "fixedincome/risk/BucketedDV01.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/curves/ProjectionCurveBootstrapper.h"
#include "fixedincome/pricing/SwapPricer.h"
#include <vector>
#include <cmath>
#include <stdexcept>

namespace fixedincome
{
	std::vector<double> BucketedDV01::discountCurveDV01(
		const InterestRateSwap& IRS,
		const std::vector<OISHelper>& OISs,
		const std::vector<DepositHelper>& deposits,
		const std::vector<FRAHelper>& fras,
		const std::vector<SwapHelper>& swaps,
		const double bumpSize)
	{

		if (!std::isfinite(bumpSize) || bumpSize <= 0.0)
		{
			throw std::invalid_argument(
				"bumpSize must be positive and finite.");
		}

		std::vector<double> bucketedDV01;

		for (std::size_t i = 0; i < OISs.size(); ++i)
		{
			// bump up
			std::vector<OISHelper> bumpOISUp(
				BucketedDV01::bumpOISQuote(
					OISs,
					i,
					bumpSize));

			std::unique_ptr<DiscountCurve> discountCurveUp =
				CurveBootstrapper::bootstrap(
					bumpOISUp);

			auto projectionCurveUp =
				ProjectionCurveBootstrapper::bootstrap(
					*discountCurveUp,
					deposits,
					fras,
					swaps);

			double pvUp =
				SwapPricer::presentValue(
					IRS,
					*discountCurveUp,
					*projectionCurveUp);

			// bump down
			std::vector<OISHelper> bumpOISDown(
				BucketedDV01::bumpOISQuote(
					OISs,
					i,
					-bumpSize));

			std::unique_ptr<DiscountCurve> discountCurveDown =
				CurveBootstrapper::bootstrap(
					bumpOISDown);

			auto projectionCurveDown =
				ProjectionCurveBootstrapper::bootstrap(
					*discountCurveDown,
					deposits,
					fras,
					swaps);

			double pvDown =
				SwapPricer::presentValue(
					IRS,
					*discountCurveDown,
					*projectionCurveDown);

			double DV01 = (pvDown - pvUp) * 0.0001 / (2.0 * bumpSize);
			bucketedDV01.push_back(DV01);

		}

		return bucketedDV01;
	}


	std::vector<BucketedDV01Result> BucketedDV01::projectionCurveDV01(
		const InterestRateSwap& IRS,
		const DiscountCurve& discountCurve,
		const std::vector<DepositHelper>& deposits,
		const std::vector<FRAHelper>& fras,
		const std::vector<SwapHelper>& swaps,
		double bumpSize)
	{
		if (!std::isfinite(bumpSize) || bumpSize <= 0.0)
		{
			throw std::invalid_argument(
				"bumpSize must be positive and finite.");
		}

		std::vector<BucketedDV01Result> results;

		for (std::size_t i = 0; i < deposits.size(); ++i)
		{
			auto bumpedDepositsUp = BucketedDV01::bumpDepositQuote(
				deposits,
				i,
				bumpSize);

			auto projectionCurveUp =
				ProjectionCurveBootstrapper::bootstrap(
					discountCurve,
					bumpedDepositsUp,
					fras,
					swaps);

			double pvUp =
				SwapPricer::presentValue(
					IRS,
					discountCurve,
					*projectionCurveUp);

			const auto& bumpedDepositsDown = BucketedDV01::bumpDepositQuote(
				deposits,
				i,
				-bumpSize);

			auto projectionCurveDown =
				ProjectionCurveBootstrapper::bootstrap(
					discountCurve,
					bumpedDepositsDown,
					fras,
					swaps);

			double pvDown =
				SwapPricer::presentValue(
					IRS,
					discountCurve,
					*projectionCurveDown);

			double DV01 = (pvDown - pvUp) * 0.0001 / (2.0 * bumpSize);

			results.push_back(
				{
					"Deposit",
					deposits[i].maturity(),
					DV01});
		}


		for (std::size_t i = deposits.size(); i < deposits.size() + fras.size(); ++i)
		{
			auto bumpedFRAUp = BucketedDV01::bumpFRAQuote(
				fras,
				i - deposits.size(),
				bumpSize);

			auto projectionCurveUp =
				ProjectionCurveBootstrapper::bootstrap(
					discountCurve,
					deposits,
					bumpedFRAUp,
					swaps);

			double pvUp =
				SwapPricer::presentValue(
					IRS,
					discountCurve,
					*projectionCurveUp);

			const auto& bumpedFRADown = BucketedDV01::bumpFRAQuote(
				fras,
				i - deposits.size(),
				-bumpSize);

			auto projectionCurveDown =
				ProjectionCurveBootstrapper::bootstrap(
					discountCurve,
					deposits,
					bumpedFRADown,
					swaps);

			double pvDown =
				SwapPricer::presentValue(
					IRS,
					discountCurve,
					*projectionCurveDown);

			double DV01 = (pvDown - pvUp) * 0.0001 / (2.0 * bumpSize);
			results.push_back(
				{
					"FRA",
					fras[i - deposits.size()].endTime(),
					DV01 });
		}

		for (std::size_t i = deposits.size() + fras.size(); 
			i < deposits.size() + fras.size() + swaps.size(); 
			++i)
		{
			auto bumpedSwapUp = BucketedDV01::bumpSwapQuote(
				swaps,
				i - deposits.size() - fras.size(),
				bumpSize);

			auto projectionCurveUp =
				ProjectionCurveBootstrapper::bootstrap(
					discountCurve,
					deposits,
					fras,
					bumpedSwapUp);

			double pvUp =
				SwapPricer::presentValue(
					IRS,
					discountCurve,
					*projectionCurveUp);

			const auto& bumpedSwapDown = BucketedDV01::bumpSwapQuote(
				swaps,
				i - deposits.size() - fras.size(),
				-bumpSize);

			auto projectionCurveDown =
				ProjectionCurveBootstrapper::bootstrap(
					discountCurve,
					deposits,
					fras,
					bumpedSwapDown);

			double pvDown =
				SwapPricer::presentValue(
					IRS,
					discountCurve,
					*projectionCurveDown);

			double DV01 = (pvDown - pvUp) * 0.0001 / (2.0 * bumpSize);
			results.push_back(
				{
					"Swap",
					swaps[i - deposits.size() - fras.size()].maturity(),
					DV01 });
		}

		return results;
	}



	std::vector<OISHelper> BucketedDV01::bumpOISQuote(
		const std::vector<OISHelper>& OISs,
		std::size_t bumpIndex,
		double bumpSize)
	{
		std::vector<OISHelper> bumpedHelpers;

		for (std::size_t i = 0; i < OISs.size(); ++i)
		{
			const auto& ois = OISs[i];
			double rate = ois.swapRate();
			if (i == bumpIndex)
			{
				rate += bumpSize;
			}

			bumpedHelpers.push_back(
				OISHelper(
					ois.maturity(),
					rate,
					ois.paymentTimes(),
					ois.accrualFactors()));
		}

		return bumpedHelpers;
	}



	std::vector<DepositHelper> BucketedDV01::bumpDepositQuote(
		const std::vector<DepositHelper>& deposits,
		std::size_t bumpIndex,
		double bumpSize)
	{
		std::vector<DepositHelper> bumpedDepositHelpers;

		for (std::size_t i = 0; i < deposits.size(); ++i)
		{
			const auto& deposit = deposits[i];
			double rate = deposit.rate();
			if (i == bumpIndex)
			{
				rate += bumpSize;
			}

			bumpedDepositHelpers.push_back(
				DepositHelper(
					deposit.maturity(),
					rate,
					deposit.accrualFactor()));
		}

		return bumpedDepositHelpers;
	}



	std::vector<FRAHelper> BucketedDV01::bumpFRAQuote(
		const std::vector<FRAHelper>& fras,
		std::size_t bumpIndex,
		double bumpSize)
	{
		std::vector<FRAHelper> bumpedFRAHelpers;

		for (std::size_t i = 0; i < fras.size(); ++i)
		{
			const auto& fra = fras[i];
			double rate = fra.rate();
			if (i == bumpIndex)
			{
				rate += bumpSize;
			}
			bumpedFRAHelpers.push_back(
				FRAHelper(
					fra.startTime(),
					fra.endTime(),
					rate,
					fra.accrualFactor()));
		}

		return bumpedFRAHelpers;
	}



	std::vector<SwapHelper> BucketedDV01::bumpSwapQuote(
		const std::vector<SwapHelper>& swaps,
		std::size_t bumpIndex,
		double bumpSize)
	{
		std::vector <SwapHelper> bumpedSwapHelpers;

		for (std::size_t i = 0; i < swaps.size(); ++i)
		{
			const auto& swap = swaps[i];
			double swapRate = swap.swapRate();
			if (i == bumpIndex)
			{
				swapRate += bumpSize;
			}

			bumpedSwapHelpers.push_back(
				SwapHelper(
					swap.maturity(),
					swapRate,
					swap.paymentTimes(),
					swap.accrualFactors()));
		}

		return bumpedSwapHelpers;
	}

}