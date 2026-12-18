#include "fixedincome/pricing/Bachelier.h"
#include <stdexcept>
#include <numbers>
#include <algorithm>
#include <cmath>

namespace fixedincome
{
	double Bachelier::callPrice(
		double forward,
		double strike,
		double volatility,
		double expiry,
		double discountFactor)
	{
		Bachelier::validateInputs(
			forward,
			strike,
			volatility,
			expiry,
			discountFactor);

		if (volatility == 0.0 || expiry == 0.0)
		{
			return discountFactor * std::max(forward - strike, 0.0);
		}

		double d = (forward - strike) / (volatility * std::sqrt(expiry));
		double C = discountFactor * ((forward - strike) * Bachelier::normalCDF(d)
			+ volatility * std::sqrt(expiry) * Bachelier::normalPDF(d));

		return C;
	}

	double Bachelier::putPrice(
		double forward,
		double strike,
		double volatility,
		double expiry,
		double discountFactor)
	{
		Bachelier::validateInputs(
			forward,
			strike,
			volatility,
			expiry,
			discountFactor);

		if (volatility == 0.0 || expiry == 0.0)
		{
			return discountFactor * std::max(strike - forward, 0.0);
		}

		double d = (forward - strike) / (volatility * std::sqrt(expiry));
		double P = discountFactor * ((strike - forward) * Bachelier::normalCDF(-d)
			+ volatility * std::sqrt(expiry) * Bachelier::normalPDF(d));

		return P;
	}

	double Bachelier::normalCDF(double x)
	{
		return 0.5 * std::erfc(- x / std::sqrt(2));
	}

	double Bachelier::normalPDF(double x)
	{
		return std::exp(- x * x / 2) / std::sqrt(2 * std::numbers::pi);
	}

	void Bachelier::validateInputs(
		double forward,
		double strike,
		double volatility,
		double expiry,
		double discountFactor)
	{
		if (!std::isfinite(forward))
		{
			throw std::invalid_argument(
				"Invalid forward rate value.");
		}

		if (!std::isfinite(strike))
		{
			throw std::invalid_argument(
				"Invalid strike value.");
		}

		if (volatility < 0.0 || !std::isfinite(volatility))
		{
			throw std::invalid_argument(
				"volatility must be non-negative and finite.");
		}

		if (expiry < 0.0 || !std::isfinite(expiry))
		{
			throw std::invalid_argument(
				"expiry must be non-negative and finite.");
		}

		if (discountFactor <= 0.0 || !std::isfinite(discountFactor))
		{
			throw std::invalid_argument(
				"discountFactor must be positive and finite.");
		}
	}

}