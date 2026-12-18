#pragma once
#include "fixedincome/instruments/CapFloor.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/volatility/VolatilitySurface.h"
#include <vector>

namespace fixedincome
{
	class CapFloorPricer
	{
	public:
		static double presentValue(
			const CapFloor& instrument,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve,
			const std::vector<double>& volatilities);

		static double presentValue(
			const CapFloor& instrument,
			const DiscountCurve& discountCurve,
			const DiscountCurve& projectionCurve,
			const VolatilitySurface& volatilitySurface);
	};
}