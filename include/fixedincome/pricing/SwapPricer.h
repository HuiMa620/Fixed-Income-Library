#pragma once
#include "fixedincome/instruments/InterestRateSwap.h"
#include "fixedincome/curves/DiscountCurve.h"

namespace fixedincome
{
	class SwapPricer
	{
	public:
		static double annuity(
			const InterestRateSwap& swap,
			const DiscountCurve& curve);

		static double fixedLegPV(
			const InterestRateSwap& swap,
			const DiscountCurve& curve);



		// single curve
		static double floatingLegPV(
			const InterestRateSwap& swap,
			const DiscountCurve& curve);

		// single curve
		static double parRate(
			const InterestRateSwap& swap,
			const DiscountCurve& curve);

		// single curve
		static double presentValue(
			const InterestRateSwap& swap,
			const DiscountCurve& curve);



		// multi curve
		static double floatingLegPV(
			const InterestRateSwap& swap,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve);

		// multi curve
		static double parRate(
			const InterestRateSwap& swap,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve);

		// multi curve
		static double presentValue(
			const InterestRateSwap& swap,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve);
	};
}