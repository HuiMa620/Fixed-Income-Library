#include "fixedincome/numerical/LinearInterpolator.h"
#include <stdexcept>

namespace fixedincome
{
	LinearInterpolator::LinearInterpolator(
		const std::vector<double>& xValues,
		const std::vector<double>& yValues)
	: xValues_(xValues),
	  yValues_(yValues)
	{ // check validation of input data
		if (xValues_.size() != yValues_.size())
		{
			throw std::invalid_argument(
				"Inconsistent vector length of X and Y values.");
		}

		if (xValues_.size() < 2)
		{
			throw std::invalid_argument(
				"Less than two node points.");
		}

		for (std::size_t i = 0; i + 1< xValues_.size(); ++i)
		{
			if (xValues_[i + 1] <= xValues_[i])
			{
				throw std::invalid_argument(
					"xValues must be monotonically increasing.");
			}
		}
	}

	double LinearInterpolator::interpolate(double x) const
	{
		if (x < xValues_.front() || x > xValues_.back())
		{
			throw std::out_of_range("Extrapolation is not allowed.");
		}

		for (std::size_t i = 0; i + 1 < xValues_.size(); ++i)
		{
			if (xValues_[i] <= x && x <= xValues_[i + 1])
			{
				// interpolate
				double y = yValues_[i]
					+ (x - xValues_[i]) * (yValues_[i + 1] - yValues_[i]) / (xValues_[i + 1] - xValues_[i]);
				return y;
			}
		}

		throw std::runtime_error(
			"Failed to locate interpolation interval.");
	}
}