#include "fixedincome/pricing/CapFloorPricer.h"
#include "fixedincome/instruments/CapFloor.h"
#include "fixedincome/instruments/CapletFloorlet.h"
#include "fixedincome/pricing/CapletFloorletPricer.h"
#include "fixedincome/curves/DiscountCurve.h"
#include <vector>
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	double CapFloorPricer::presentValue(
		const CapFloor& instrument,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve,
		const std::vector<double>& volatilities)
	{
		const auto& periods = instrument.periods();
		if (volatilities.size() != periods.size())
		{
			throw std::invalid_argument(
				"Number of volatilities must match number of periods.");
		}

		double PV = 0.0;
		for (std::size_t i = 0; i < periods.size(); ++i)
		{
			PV += CapletFloorletPricer::presentValue(
				periods[i],
				discountCurve,
				projectionCurve,
				volatilities[i]);
		}

		return PV;
	}



	double CapFloorPricer::presentValue(
		const CapFloor& instrument,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve,
		const VolatilitySurface& volatilitySurface)
	{
		const auto& periods = instrument.periods();
		std::vector<double> volatilities(periods.size());

		for (std::size_t i = 0; i < periods.size(); ++i)
		{
			const auto& product = periods[i];
			volatilities[i] = volatilitySurface.volatility(
				product.startTime(),
				product.strike());
		}

		return CapFloorPricer::presentValue(
			instrument,
			discountCurve,
			projectionCurve,
			volatilities);
	}
}