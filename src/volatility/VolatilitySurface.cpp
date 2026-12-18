#include "fixedincome/volatility/VolatilitySurface.h"
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iterator>
#include <cmath>

namespace fixedincome
{
	VolatilitySurface::VolatilitySurface(
		const std::vector<double>& expiries,
		const std::vector<double>& strikes,
		const std::vector<std::vector<double>>& volatilities,
		VolatilityInterpolation interpolation)
		: expiries_(expiries),
		strikes_(strikes),
		volatilities_(volatilities),
		interpolation_(interpolation)
	{
		if (expiries_.size() < 2)
		{
			throw std::invalid_argument(
				"expiries must have at leat two elements.");
		}

		if (strikes_.size() < 2)
		{
			throw std::invalid_argument(
				"strikes must have at leat two elements.");
		}

		for (std::size_t i = 0; i + 1 < expiries_.size(); ++i)
		{
			if (expiries_[i] >= expiries_[i + 1])
			{
				throw std::invalid_argument(
					"expiries must be increasing.");
			}

			if (!std::isfinite(expiries_[i]) || !std::isfinite(expiries_[i + 1])
			|| expiries_[i] <= 0.0 || expiries_[i + 1] <= 0.0)
			{
				throw std::invalid_argument(
					"Expiries must be positive and finite.");
			}
		}

		for (std::size_t i = 0; i + 1 < strikes_.size(); ++i)
		{
			if (strikes_[i] >= strikes_[i + 1])
			{
				throw std::invalid_argument(
					"strikes must be increasing.");
			}

			if (!std::isfinite(strikes_[i]) || !std::isfinite(strikes_[i + 1]))
			{
				throw std::invalid_argument(
					"strikes must be positive.");
			}
		}

		if (volatilities_.size() != expiries_.size())
		{
			throw std::invalid_argument(
				"volatilities and expiries must have the same size.");
		}

		for (std::size_t i = 0; i < volatilities_.size(); ++i)
		{
			if (volatilities_[i].size() != strikes_.size())
			{
				throw std::invalid_argument(
					"strikes size and volatilities row do not match.");
			}
		}

		for (std::size_t i = 0; i < volatilities_.size(); ++i)
		{
			for (std::size_t j = 0; j < volatilities_[i].size(); ++j)
			{
				if (volatilities_[i][j] < 0.0 || !std::isfinite(volatilities_[i][j]))
				{
					throw std::invalid_argument(
						"volatilities must be non-negative and finite.");
				}
			}
		}

		if (interpolation != VolatilityInterpolation::LinearVolatility
			&& interpolation != VolatilityInterpolation::LinearTotalVariance)
		{
			throw std::invalid_argument(
				"Invalid interpolation enum.");
		}

	}



	double VolatilitySurface::volatility(
		double expiry,
		double strike) const
	{
		if (!std::isfinite(expiry) || !std::isfinite(strike))
		{
			throw std::invalid_argument(
				"expiry and strike must be finite.");
		}

		if (expiry < expiries_.front() || expiry > expiries_.back())
		{
			throw std::invalid_argument(
				"expiry input is outside volatility surface.");
		}

		if (strike < strikes_.front() || strike > strikes_.back())
		{
			throw std::invalid_argument(
				"strike input is outside volatility surface.");
		}

		auto expiryIt = std::lower_bound(
			expiries_.begin(),
			expiries_.end(),
			expiry);

		std::size_t i;

		if (expiryIt == expiries_.begin())
		{
			i = 0;
		}
		else if (expiryIt == expiries_.end())
		{
			i = expiries_.size() - 2;
		}
		else
		{
			i = std::distance(expiries_.begin(), expiryIt) - 1;
		}

		auto strikeIt = std::lower_bound(
			strikes_.begin(),
			strikes_.end(),
			strike);

		std::size_t j;

		if (strikeIt == strikes_.begin())
		{
			j = 0;
		}
		else if (strikeIt == strikes_.end())
		{
			j = strikes_.size() - 2;
		}
		else
		{
			j = std::distance(strikes_.begin(), strikeIt) - 1;
		}

		double v11 = volatilities_[i][j];
		double v12 = volatilities_[i][j + 1];
		double v21 = volatilities_[i + 1][j];
		double v22 = volatilities_[i + 1][j + 1];

		double a = (expiry - expiries_[i]) / (expiries_[i + 1] - expiries_[i]);
		double b = (strike - strikes_[j]) / (strikes_[j + 1] - strikes_[j]);

		if (interpolation_ == VolatilityInterpolation::LinearVolatility)
		{
			double interpolatedVol = (1.0 - a) * (1.0 - b) * v11
				+ (1.0 - a) * b * v12
				+ a * (1.0 - b) * v21
				+ a * b * v22;

			return interpolatedVol;
		}
		else if (interpolation_ == VolatilityInterpolation::LinearTotalVariance)
		{
			double w11 = v11 * v11 * expiries_[i];
			double w12 = v12 * v12 * expiries_[i];
			double w21 = v21 * v21 * expiries_[i + 1];
			double w22 = v22 * v22 * expiries_[i + 1];

			double interpolatedVariance = (1.0 - a) * (1.0 - b) * w11
				+ (1.0 - a) * b * w12 + a * (1.0 - b) * w21 + a * b * w22;

			return std::sqrt(interpolatedVariance / expiry);
		}

	}

}