#pragma once
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/instruments/CapletFloorlet.h"
#include "fixedincome/volatility/VolatilitySurface.h"

namespace fixedincome
{
	class CapletFloorletPricer
	{
	public:
		static double presentValue(
			const CapletFloorlet& instrument,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve,
			double volatility);

		static double presentValue(
			const CapletFloorlet& instrument,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve,
			const VolatilitySurface& volatilitySurface);
	};
}