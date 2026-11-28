#include "fixedincome/curves/ParallelShiftedCurve.h"
#include "fixedincome/curves/DiscountCurve.h"
#include <cmath>

namespace fixedincome
{
	ParallelShiftedCurve::ParallelShiftedCurve(
		const DiscountCurve& baseCurve,
		double shift)
		: baseCurve_(baseCurve),
		shift_(shift)
	{

	}

	double ParallelShiftedCurve::discount(double t) const
	{
		return baseCurve_.discount(t) * std::exp( - shift_ * t );
	}

}