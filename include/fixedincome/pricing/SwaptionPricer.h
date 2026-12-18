#pragma once
#include "fixedincome/instruments/EuropeanSwaption.h"
#include "fixedincome/volatility/VolatilitySurface.h"
#include "fixedincome/curves/DiscountCurve.h"

namespace fixedincome
{
	class SwaptionPricer
	{
	public:
		static double presentValue(
			const EuropeanSwaption& swaption,
			const DiscountCurve& curve,
			double volatilty);

		static double presentValue(
			const EuropeanSwaption& swaption,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve,
			double volatility);

		static double presentValue(
			const EuropeanSwaption& swaption,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve,
			const VolatilitySurface& volatilitySurface);
	};
}
