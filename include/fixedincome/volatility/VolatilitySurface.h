#pragma once
#include <vector>

namespace fixedincome
{
	enum class VolatilityInterpolation
	{
		LinearVolatility,
		LinearTotalVariance
	};

	class VolatilitySurface
	{
	public:
		VolatilitySurface(
			const std::vector<double>& expiries,
			const std::vector<double>& strike,
			const std::vector<std::vector<double>>& volatilities,
			VolatilityInterpolation interpolation);

		double volatility(
			double expiry,
			double strike) const;

	private:
		std::vector<double> expiries_;
		std::vector<double> strikes_;
		std::vector< std::vector<double>> volatilities_;

		VolatilityInterpolation interpolation_;
	};

}