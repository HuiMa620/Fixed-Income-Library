#include "fixedincome/curves/ProjectionCurveBootstrapper.h"
#include "fixedincome/curves/LogLinearDiscountCurve.h"
#include "fixedincome/pricing/SwapPricer.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/numerical/RootSolver.h"
#include <vector>
#include <stdexcept>
#include <cmath>
#include <memory>

namespace fixedincome
{
	std::unique_ptr<DiscountCurve> ProjectionCurveBootstrapper::bootstrap(
		const DiscountCurve& discountCurve,
		const std::vector<DepositHelper>& deposits,
		const std::vector<FRAHelper>& fras,
		const std::vector<SwapHelper>& swaps)
	{
		std::vector<double> times;
		std::vector<double> projectionFactors;

		times.push_back(0.0);
		projectionFactors.push_back(1.0);

		for (const auto& deposit : deposits)
		{
			double D = deposit.impliedDiscountFactor();
			double newTime = deposit.maturity();
			ProjectionCurveBootstrapper::validateNewNodeTime(newTime, times);
			times.push_back(newTime);
			projectionFactors.push_back(D);
		}

		for (const auto& fra : fras)
		{
			double startD = ProjectionCurveBootstrapper::findProjectionFactor(
				fra.startTime(),
				discountCurve,
				times,
				projectionFactors);

			double newTime = fra.endTime();
			ProjectionCurveBootstrapper::validateNewNodeTime(newTime, times);
			times.push_back(newTime);
			double endD = fra.impliedDiscountFactor(startD);
			projectionFactors.push_back(endD);
		}

		for (const auto& swap : swaps)
		{
			double newTime = swap.maturity();
			validateNewNodeTime(
				newTime,
				times);

			double maturityD = bootstrapSwapProjectionFactor(
				swap,
				discountCurve,
				times,
				projectionFactors);

			times.push_back(newTime);
			projectionFactors.push_back(maturityD);
		}

		return std::make_unique<LogLinearDiscountCurve>(
			times, projectionFactors);
	}



	double ProjectionCurveBootstrapper::findProjectionFactor(
		double time,
		const DiscountCurve& discountCurve,
		const std::vector<double>& times,
		const std::vector<double>& projectionFactors)
	{
		for (std::size_t i = 0; i < times.size(); ++i)
		{
			if (std::abs(times[i] - time) < 1e-12)
			{
				return projectionFactors[i];
			}
		}

		throw std::invalid_argument(
			"Projection factor not found in projectionFactors.");
	}



	void ProjectionCurveBootstrapper::validateNewNodeTime(
		double newTime,
		const std::vector<double>& times)
	{
		if (newTime <= times.back())
		{
			throw std::invalid_argument(
				"Curve node times must be strictly increasing.");
		}
	}



	double ProjectionCurveBootstrapper::bootstrapSwapProjectionFactor(
		const SwapHelper& swap,
		const DiscountCurve& discountCurve,
		const std::vector<double>& times,
		const std::vector<double>& projectionFactors)
	{
		double maturity = swap.maturity();
		
		auto objective = [&](double candidateD)
			{
				std::vector<double> trailTimes = times;
				std::vector<double> trailProjectionFactors = projectionFactors;
				trailTimes.push_back(maturity);
				trailProjectionFactors.push_back(candidateD);
				LogLinearDiscountCurve trailCurve(
					trailTimes,
					trailProjectionFactors);

				InterestRateSwap calibrationSwap(
					1.0,
					swap.swapRate(),
					swap.paymentTimes(),
					swap.accrualFactors());

				return SwapPricer::presentValue(
					calibrationSwap,
					discountCurve,
					trailCurve);
			};

		// Assume 1e-6 < D(T) < 2.0
		double lowerBound = 1e-6;
		double upperBound = 2.0;
		double tolerance = 1e-10;
		int maxIterations = 100;

		double root = RootSolver::bisection(
			objective,
			lowerBound,
			upperBound,
			tolerance,
			maxIterations);

		return root;
	}

}