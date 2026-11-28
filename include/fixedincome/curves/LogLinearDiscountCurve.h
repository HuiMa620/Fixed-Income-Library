#pragma once
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/numerical/LinearInterpolator.h"
#include <vector>

namespace fixedincome
{
	class LogLinearDiscountCurve : public DiscountCurve
	{
	public:
		LogLinearDiscountCurve(
			const std::vector<double>& times,
			const std::vector<double>& discountFactors);

		double discount(double t) const override;

	private:
		static std::vector<double> logTransform(
			const std::vector<double>& discountFactors);

		LinearInterpolator interpolator_;
	};
}