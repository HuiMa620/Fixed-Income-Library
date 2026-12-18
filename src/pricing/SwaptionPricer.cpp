#include "fixedincome/pricing/SwaptionPricer.h"
#include "fixedincome/pricing/SwapPricer.h"
#include "fixedincome/pricing/Black76.h"
#include "fixedincome/volatility/VolatilitySurface.h"
#include "fixedincome/instruments/InterestRateSwap.h"
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	double SwaptionPricer::presentValue(
		const EuropeanSwaption& swaption,
		const DiscountCurve& curve,
		double volatility)
	{
		return SwaptionPricer::presentValue(
			swaption,
			curve,
			curve,
			volatility);
	}


	double SwaptionPricer::presentValue(
		const EuropeanSwaption& swaption,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve,
		double volatility)
	{
		if (volatility < 0.0 || !std::isfinite(volatility))
		{
			throw std::invalid_argument(
				"volatility must be nonnegative and finite.");
		}

		const auto& underlyingSwap = swaption.underlyingSwap();
		double expiry = swaption.expiry();
		auto type = swaption.type();
		double notional = underlyingSwap.notional();
		double strike = underlyingSwap.fixedRate();

		double annuity = SwapPricer::annuity(
			underlyingSwap,
			discountCurve);

		double forwardSwapRate = SwapPricer::parRate(
			underlyingSwap,
			discountCurve,
			projectionCurve);

		if (type == SwaptionType::Payer)
		{
			double optionValue = Black76::callPrice(
				forwardSwapRate,
				strike,
				volatility,
				expiry,
				1.0); // discount factor is 1.0 here to avoid repeated discount.

			return notional * annuity * optionValue;
		}
		else if (type == SwaptionType::Receiver)
		{
			double optionValue = Black76::putPrice(
				forwardSwapRate,
				strike,
				volatility,
				expiry,
				1.0); // discount factor is 1.0 here to avoid repeated discount.

			return notional * annuity * optionValue;
		}
		else
		{
			throw std::invalid_argument(
				"Invalid swaptionType.");
		}
	}


	double SwaptionPricer::presentValue(
		const EuropeanSwaption& swaption,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve,
		const VolatilitySurface& volatilitySurface)
	{
		const auto& swap = swaption.underlyingSwap();

		double sigma = volatilitySurface.volatility(
			swaption.expiry(),
			swap.fixedRate());

		return SwaptionPricer::presentValue(
			swaption,
			discountCurve,
			projectionCurve,
			sigma);
	}
}