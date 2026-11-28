#pragma once
#include "fixedincome/instruments/FixedRateBond.h"
#include "fixedincome/core/Date.h"
#include "fixedincome/core/DayCount.h"

namespace fixedincome
{
	class BondPricer
	{
	public:
		static double dirtyPriceFromYield(
			const FixedRateBond& bond,
			const Date& settlementDate,
			double yield,
			int compoundingFrequency,
			const DayCount& dayCount);

		static double accruedInterest(
			const FixedRateBond& bond,
			const Date& settlementDate,
			const DayCount& dayCount);

		static double cleanPriceFromYield(
			const FixedRateBond& bond,
			const Date& settlementDate,
			double yield,
			int compoundingFrequency,
			const DayCount& dayCount);

		static double yieldToMaturity(
			const FixedRateBond& bond,
			const Date& settlementDate,
			double marketCleanPrice,
			int compoundingFrequency,
			const DayCount& dayCount,
			double lowerYield,
			double upperYield);

		static double macaulayDuration(
			const FixedRateBond& bond,
			const Date& settlementDate,
			double yield,
			int compoundingFrequency,
			const DayCount& dayCount);

		static double modifiedDuration(
			const FixedRateBond& bond,
			const Date& settlementDate,
			double yield,
			int compoundingFrequency,
			const DayCount& dayCount);

		static double convexity(
			const FixedRateBond& bond,
			const Date& settlementDate,
			double yield,
			int compoundingFrequency,
			const DayCount& dayCount);
	};
}