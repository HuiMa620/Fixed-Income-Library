#pragma once
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/instruments/OvernightIndexSwap.h"

namespace fixedincome
{
	class OISPricer
	{
	public:
		static double annuity(
			const OvernightIndexSwap& swap,
			const DiscountCurve& curve);

		static double fixedLegPV(
			const OvernightIndexSwap& swap,
			const DiscountCurve& curve);

		static double floatingLegPV(
			const OvernightIndexSwap& swap,
			const DiscountCurve& curve);

		static double parRate(
			const OvernightIndexSwap& swap,
			const DiscountCurve& curve);

		static double presentValue(
			const OvernightIndexSwap& swap,
			const DiscountCurve& curve);
	};
}