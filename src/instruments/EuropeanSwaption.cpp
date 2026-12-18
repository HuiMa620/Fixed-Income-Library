#include "fixedincome/instruments/EuropeanSwaption.h"
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	EuropeanSwaption::EuropeanSwaption(
		const InterestRateSwap& underlyingSwap,
		double expiry,
		SwaptionType type)
		: underlyingSwap_(underlyingSwap),
		expiry_(expiry),
		type_(type)
	{
		if (expiry != underlyingSwap.startTime())
		{
			throw std::invalid_argument(
				"expiry is not eqaual to the swap startTime.");
		}

		if (expiry < 0.0 || !std::isfinite(expiry))
		{
			throw std::invalid_argument(
				"Invalid expiry value.");
		}

		if (type_ != SwaptionType::Payer && type_ != SwaptionType::Receiver)
		{
			throw std::invalid_argument(
				"Invalid SwaptionType.");
		}
	}

	const InterestRateSwap& EuropeanSwaption::underlyingSwap() const
	{
		return underlyingSwap_;
	}

	double EuropeanSwaption::expiry() const
	{
		return expiry_;
	}

	SwaptionType EuropeanSwaption::type() const
	{
		return type_;
	}

}