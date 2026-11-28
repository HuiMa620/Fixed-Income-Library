#pragma once
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/numerical/LinearInterpolator.h"
#include <vector>

namespace fixedincome
{
	class InterpolatedDiscountCurve : public DiscountCurve
	{
	public:
		InterpolatedDiscountCurve(
			const std::vector<double>& times,
			const std::vector<double>& discountFactors);

		double discount(double t) const override;

	private:
		LinearInterpolator interpolator_;
	};
}