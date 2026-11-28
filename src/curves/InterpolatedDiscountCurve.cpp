#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/InterpolatedDiscountCurve.h"
#include <vector>

namespace fixedincome
{
	InterpolatedDiscountCurve::InterpolatedDiscountCurve(
		const std::vector<double>& times,
		const std::vector<double>& discountFactors)
		: interpolator_(times, discountFactors)
	{

	}

	double InterpolatedDiscountCurve::discount(double t) const
	{
		return interpolator_.interpolate(t);
	}
}