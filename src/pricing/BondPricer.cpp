#include "fixedincome/pricing/BondPricer.h"
#include "fixedincome/numerical/RootSolver.h"
#include <functional>
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	double BondPricer::dirtyPriceFromYield(
		const FixedRateBond& bond,
		const Date& settlementDate,
		double yield,
		int compoundingFrequency,
		const DayCount& dayCount)
	{
		if (compoundingFrequency <= 0)
		{
			throw std::invalid_argument(
				"Compounding frequency must be positive.");
		}

		const std::vector<std::shared_ptr<CashFlow>>& cashFlows = bond.cashFlows();

		double price = 0.0;
		double m = static_cast<double>(compoundingFrequency);
		if (1.0 + yield / m <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid yield for the specified compounding frequency.");
		}

		for (const auto& cashFlow : cashFlows)
		{
			if (cashFlow->paymentDate() <= settlementDate)
			{
				continue;
			}
			double t = dayCount.yearFraction(settlementDate, cashFlow->paymentDate());

			double discountFactor = std::pow(1.0 + yield / m, -m * t);
			double presentValue = cashFlow->amount() * discountFactor;
			price += presentValue;
		}
		return price;

	}



	double BondPricer::accruedInterest(
		const FixedRateBond& bond,
		const Date& settlementDate,
		const DayCount& dayCount)
	{
		const std::vector<Date>& dates = bond.schedule().unadjustedDates();
		for (int i = 0; i + 1 < dates.size(); ++i)
		{
			Date accrualStart = dates[i];
			Date accrualEnd = dates[i + 1];

			if (accrualStart < settlementDate && settlementDate < accrualEnd)
			{
				double accruedFraction = dayCount.yearFraction(
					accrualStart, settlementDate);
				//accrued interest
				return bond.notional() * bond.couponRate() * accruedFraction; 
			}
		}
		return 0;
	}



	double BondPricer::cleanPriceFromYield(
		const FixedRateBond& bond,
		const Date& settlementDate,
		double yield,
		int compoundingFrequency,
		const DayCount& dayCount)
	{
		double dirtyPrice = BondPricer::dirtyPriceFromYield(
			bond,
			settlementDate,
			yield,
			compoundingFrequency,
			dayCount);

		double accruedInterest = BondPricer::accruedInterest(
			bond,
			settlementDate,
			dayCount);
		
		return dirtyPrice - accruedInterest;
	}



	double BondPricer::yieldToMaturity(
		const FixedRateBond& bond,
		const Date& settlementDate,
		double marketCleanPrice,
		int compoundingFrequency,
		const DayCount& dayCount,
		double lowerYield,
		double upperYield)
	{
		std::function<double(double)> objective =
			[&](double y)
			{
				return BondPricer::cleanPriceFromYield(
					bond,
					settlementDate,
					y,
					compoundingFrequency,
					dayCount)
					- marketCleanPrice;
			};
		double root = RootSolver::bisection(objective, lowerYield, upperYield);
		return root;
	}



	double BondPricer::macaulayDuration(
		const FixedRateBond& bond,
		const Date& settlementDate,
		double yield,
		int compoundingFrequency,
		const DayCount& dayCount)
	{
		if (compoundingFrequency <= 0)
		{
			throw std::invalid_argument(
				"Compounding frequency must be positive.");
		}

		double weightedPV = 0.0;
		double price = 0.0;

		const std::vector<std::shared_ptr<CashFlow>>& cashFlows = bond.cashFlows();
		double m = static_cast<double>(compoundingFrequency);
		if (1.0 + yield / m <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid yield for the specified compounding frequency.");
		}

		for (const auto& cashFlow : cashFlows)
		{
			if (cashFlow->paymentDate() <= settlementDate)
			{
				continue;
			}
			double t = dayCount.yearFraction(settlementDate, cashFlow->paymentDate());

			double discountFactor = std::pow(1.0 + yield / m, -m * t);
			double presentValue = cashFlow->amount() * discountFactor;
			price += presentValue;
			weightedPV += t * presentValue;
		}
		return weightedPV / price;
	}



	double BondPricer::modifiedDuration(
		const FixedRateBond& bond,
		const Date& settlementDate,
		double yield,
		int compoundingFrequency,
		const DayCount& dayCount)
	{
		double macaulayDuration = BondPricer::macaulayDuration(
			bond,
			settlementDate,
			yield,
			compoundingFrequency,
			dayCount);
		double m = static_cast<double>(compoundingFrequency);

		return macaulayDuration / (1.0 + yield / m);
	}



	double BondPricer::convexity(
		const FixedRateBond& bond,
		const Date& settlementDate,
		double yield,
		int compoundingFrequency,
		const DayCount& dayCount)
	{
		if (compoundingFrequency <= 0)
		{
			throw std::invalid_argument(
				"Compounding frequency must be positive.");
		}

		double convexityWeightedPV = 0.0;
		double price = 0.0;
		const std::vector<std::shared_ptr<CashFlow>>& cashFlows = bond.cashFlows();
		double m = static_cast<double>(compoundingFrequency);

		if (1.0 + yield / m <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid yield for the specified compounding frequency.");
		}

		for (const auto& cashFlow : cashFlows)
		{
			if (cashFlow->paymentDate() <= settlementDate)
			{
				continue;
			}
			double t = dayCount.yearFraction(settlementDate, cashFlow->paymentDate());
			double discountFactor = std::pow(1.0 + yield / m, -m * t);
			double presentValue = cashFlow->amount() * discountFactor;
			price += presentValue;
			convexityWeightedPV += t * (t + 1 / m) * presentValue;
		}

		return convexityWeightedPV / (price * (1 + yield / m) * (1 + yield / m));

	}
}