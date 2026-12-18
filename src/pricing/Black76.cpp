#include "fixedincome/pricing/Black76.h"
#include <stdexcept>
#include <cmath>
#include <algorithm>

namespace fixedincome
{
	double Black76::callPrice(
		double forward,
		double strike,
		double volatility,
		double expiry,
		double discountFactor)
	{
		Black76::validateInputs(
			forward,
			strike,
			volatility,
			expiry,
			discountFactor);

		if (expiry == 0.0 || volatility == 0.0)
		{
			return discountFactor * std::max(forward - strike, 0.0);
		}

		double d1 = Black76::d1(
			forward,
			strike,
			volatility,
			expiry);

		double d2 = Black76::d2(
			d1,
			volatility,
			expiry);

		double C = discountFactor
			* (forward * Black76::normalCDF(d1) - strike * Black76::normalCDF(d2));

		return C;
	}



	double Black76::putPrice(
		double forward,
		double strike,
		double volatility,
		double expiry,
		double discountFactor)
	{
		Black76::validateInputs(
			forward,
			strike,
			volatility,
			expiry,
			discountFactor);

		if (expiry == 0.0 || volatility == 0.0)
		{
			return discountFactor * std::max(strike - forward, 0.0);
		}

		double d1 = Black76::d1(
			forward,
			strike,
			volatility,
			expiry);

		double d2 = Black76::d2(
			d1,
			volatility,
			expiry);

		double P = discountFactor
			* (strike * Black76::normalCDF(-d2) - forward * Black76::normalCDF(-d1));

		return P;

	}



	double Black76::normalCDF(double x)
	{
		return 0.5 * std::erfc(- x / std::sqrt(2.0));
	}

	double Black76::d1(
		double forward,
		double strike,
		double volatility,
		double expiry)
	{
		return (std::log(forward / strike) + 0.5 * std::pow(volatility, 2.0) * expiry)
			/ (volatility * std::sqrt(expiry));
	}

	double Black76::d2(
		double d1,
		double volatility,
		double expiry)
	{
		return d1 - volatility * std::sqrt(expiry);
	}

	void Black76::validateInputs(
		double forward,
		double strike,
		double volatility,
		double expiry,
		double discountFactor)
	{
		if (forward <= 0.0 || !std::isfinite(forward))
		{
			throw std::invalid_argument(
				"forward rate must be positive and finite.");
		}

		if (strike <= 0.0 || !std::isfinite(strike))
		{
			throw std::invalid_argument(
				"strike rate must be positive and finite.");
		}

		if (discountFactor <= 0.0 || !std::isfinite(discountFactor))
		{
			throw std::invalid_argument(
				"discountFactor must be positive and finite.");
		}

		if (expiry < 0.0 || !std::isfinite(expiry))
		{
			throw std::invalid_argument(
				"expiry must be nonnegative and finite");
		}

		if (volatility < 0.0 || !std::isfinite(volatility))
		{
			throw std::invalid_argument(
				"volatility must be nonnegative and finite.");
		}
	}

}