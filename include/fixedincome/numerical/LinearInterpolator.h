#pragma once
#include <vector>

namespace fixedincome
{
	class LinearInterpolator
	{
	public:
		LinearInterpolator(
			const std::vector<double>& xValues,
			const std::vector<double>& yValues);
		
		double interpolate(double x) const;

	private:
		std::vector<double> xValues_;
		std::vector<double> yValues_;
	};
}