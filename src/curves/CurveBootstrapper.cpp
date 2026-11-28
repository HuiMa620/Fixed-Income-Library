#include "fixedincome/curves/CurveBootstrapper.h"
#include "fixedincome/curves/LogLinearDiscountCurve.h"
#include "fixedincome/numerical/RootSolver.h"
#include "fixedincome/curves/DiscountCurve.h"
#include <vector>
#include <stdexcept>
#include <cmath>
#include <memory>

namespace fixedincome
{
	std::unique_ptr<DiscountCurve> CurveBootstrapper::bootstrap(
		const std::vector<DepositHelper>& deposits,
		const std::vector<FRAHelper>& fras,
		const std::vector<SwapHelper>& swaps)
	{
		std::vector<double> times;
		std::vector<double> discountFactors;

		times.push_back(0.0);
		discountFactors.push_back(1.0);

		for (const auto& deposit : deposits)
		{
			double D = deposit.impliedDiscountFactor();
			double newTime = deposit.maturity();
			CurveBootstrapper::validateNewNodeTime(newTime, times);
			times.push_back(newTime);
			discountFactors.push_back(D);
		}

		for (const auto& fra : fras)
		{
			double startD = CurveBootstrapper::findDiscountFactor(
				fra.startTime(),
				times,
				discountFactors);

			double newTime = fra.endTime();
			CurveBootstrapper::validateNewNodeTime(newTime, times);
			times.push_back(newTime);
			double endD = fra.impliedDiscountFactor(startD);
			discountFactors.push_back(endD);
		}

		

		for (const auto& swap : swaps)
		{
			double newTime = swap.maturity();
			validateNewNodeTime(
				newTime,
				times);

			double maturityD = bootstrapSwapDiscountFactor(
				swap,
				times,
				discountFactors);

			times.push_back(newTime);
			discountFactors.push_back(maturityD);
		}

		return std::make_unique<LogLinearDiscountCurve>(
			times, discountFactors);
	}



	std::unique_ptr<DiscountCurve> CurveBootstrapper::bootstrap(
		const std::vector<OISHelper>& oisHelpers)
	{
		std::vector<double> times;
		std::vector<double> discountFactors;

		times.push_back(0.0);
		discountFactors.push_back(1.0);

		for (const auto& ois : oisHelpers)
		{
			double newTime = ois.maturity();
			validateNewNodeTime(
				newTime,
				times);

			double maturityD = bootstrapOISDiscountFactor(
				ois,
				times,
				discountFactors);

			times.push_back(newTime);
			discountFactors.push_back(maturityD);
		}

		return std::make_unique<LogLinearDiscountCurve>(
			times, discountFactors);
	}



	double CurveBootstrapper::findDiscountFactor(
		double time,
		const std::vector<double>& times,
		const std::vector<double>& discountFactors)
	{
		for (std::size_t i = 0; i < times.size(); ++i)
		{
			if (std::abs(times[i] - time) < 1e-12)
			{
				return discountFactors[i];
			}
		}

		throw std::invalid_argument(
			"Discount factor not found in discountFactors.");
	}

	void CurveBootstrapper::validateNewNodeTime(
		double newTime,
		const std::vector<double>& times)
	{
		if (newTime <= times.back())
		{
			throw std::invalid_argument(
				"Curve node times must be strictly increasing.");
		}
	}



	double CurveBootstrapper::bootstrapSwapDiscountFactor(
		const SwapHelper& swap,
		const std::vector<double>& times,
		const std::vector<double>& discountFactors)
	{
		double maturity = swap.maturity();
		const auto& paymentTimes = swap.paymentTimes();
		const auto& accrualFactors = swap.accrualFactors();
		double swapRate = swap.swapRate();

		auto objective = [&](double candidateD)
			{
				std::vector<double> trialTimes = times;
				std::vector<double> trialDiscountFactors = discountFactors;
				trialTimes.push_back(maturity);
				trialDiscountFactors.push_back(candidateD);
				LogLinearDiscountCurve trialCurve(
					trialTimes,
					trialDiscountFactors);

				// Calculated fixed leg PV
				double fixedLegAnnuity = 0.0;
				for (std::size_t i = 0; i < paymentTimes.size(); ++i)
				{
					double D = trialCurve.discount(paymentTimes[i]);

					fixedLegAnnuity += accrualFactors[i] * D;
				}

				// Create pricing error
				double fixedLeg = swapRate * fixedLegAnnuity;
				double floatingLeg = 1.0 - candidateD;

				// Return the expression fixedLeg - floatingLeg = 0 to solve the root.
				return fixedLeg - floatingLeg;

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



	double CurveBootstrapper::bootstrapOISDiscountFactor(
		const OISHelper& ois,
		const std::vector<double>& times,
		const std::vector<double>& discountFactors)
	{
		double maturity = ois.maturity();
		const auto& paymentTimes = ois.paymentTimes();
		const auto& accrualFactors = ois.accrualFactors();
		double swapRate = ois.swapRate();

		auto objective = [&](double candidateD)
			{
				std::vector<double> trialTimes = times;
				std::vector<double> trialDiscountFactors = discountFactors;
				trialTimes.push_back(maturity);
				trialDiscountFactors.push_back(candidateD);
				LogLinearDiscountCurve trialCurve(
					trialTimes,
					trialDiscountFactors);

				// Calculated fixed leg PV
				double fixedLegAnnuity = 0.0;
				for (std::size_t i = 0; i < paymentTimes.size(); ++i)
				{
					double D = trialCurve.discount(paymentTimes[i]);

					fixedLegAnnuity += accrualFactors[i] * D;
				}

				// Create pricing error
				double fixedLeg = swapRate * fixedLegAnnuity;
				double floatingLeg = 1.0 - candidateD;

				// Return the expression fixedLeg - floatingLeg = 0 to solve the root.
				return fixedLeg - floatingLeg;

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

