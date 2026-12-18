#include "fixedincome/pricing/CapletFloorletPricer.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/instruments/CapletFloorlet.h"
#include "fixedincome/pricing/Black76.h"
#include <cmath>
#include <stdexcept>

namespace fixedincome
{
	double CapletFloorletPricer::presentValue(
		const CapletFloorlet& instrument,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve,
		double volatility)
	{
		double N = instrument.notional();
		double T1 = instrument.startTime();
		double T2 = instrument.endTime();
		double K = instrument.strike();
		double alpha = instrument.accrualFactor();

		double F = (projectionCurve.discount(T1) / projectionCurve.discount(T2) - 1.0)
			/ alpha;
		double D = discountCurve.discount(T2);

		double optionPrice;
		if (instrument.type() == OptionType::Caplet)
		{
			optionPrice = Black76::callPrice(
				F,
				K,
				volatility,
				T1,
				D);
		}
		else if (instrument.type() == OptionType::Floorlet)
		{
			optionPrice = Black76::putPrice(
				F,
				K,
				volatility,
				T1,
				D);
		}
		else
		{
			throw std::invalid_argument(
				"Invalid OptionType.");
		}

		double PV = N * alpha * optionPrice;

		return PV;
	}

	double CapletFloorletPricer::presentValue(
		const CapletFloorlet& instrument,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve,
		const VolatilitySurface& volatilitySurface)
	{
		double sigma = volatilitySurface.volatility(
			instrument.startTime(),
			instrument.strike());

		return presentValue(
			instrument,
			discountCurve,
			projectionCurve,
			sigma);
	}
}