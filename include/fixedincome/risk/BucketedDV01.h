#pragma once
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/DiscountCurve.h"
#include <vector>
#include <string>

namespace fixedincome
{
	struct BucketedDV01Result
	{
		std::string instrumentType;
		double maturity;
		double dv01;
	};

	class BucketedDV01
	{
	public:
		
		static std::vector<double> discountCurveDV01(
			const InterestRateSwap& IRS,
			const std::vector<OISHelper>& OISs,
			const std::vector<DepositHelper>& deposits,
			const std::vector<FRAHelper>& fras,
			const std::vector<SwapHelper>& swaps,
			double bumpSize = 0.0001);

		static std::vector<BucketedDV01Result> projectionCurveDV01(
			const InterestRateSwap& IRS,
			const DiscountCurve& discountCurve,
			const std::vector<DepositHelper>& deposits,
			const std::vector<FRAHelper>& fras,
			const std::vector<SwapHelper>& swaps,
			double bumpSize = 0.0001);

	private:
		static std::vector<OISHelper> bumpOISQuote(
			const std::vector<OISHelper>& OISs,
			std::size_t bumpIndex,
			double bumpSize);

		static std::vector<DepositHelper> bumpDepositQuote(
			const std::vector<DepositHelper>& deposits,
			std::size_t bumpIndex,
			double bumpSize);

		static std::vector<FRAHelper> bumpFRAQuote(
			const std::vector<FRAHelper>& fras,
			std::size_t bumpIndex,
			double bumpSize);

		static std::vector<SwapHelper> bumpSwapQuote(
			const std::vector<SwapHelper>& swaps,
			std::size_t bumpIndex,
			double bumpSize);
	};
}