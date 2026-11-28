#include "fixedincome/curves/ZeroCurve.h"
#include <vector>
#include <cmath>

namespace fixedincome
{
	ZeroCurve::ZeroCurve(
		const std::vector<double>& times,
		const std::vector<double>& zeroRates)
		: interpolator_(times, zeroRates)
	{

	}
	
	double ZeroCurve::zeroRate(double t) const
	{
		return interpolator_.interpolate(t);
	}
	

	double ZeroCurve::discount(double t) const
	{
		double z = ZeroCurve::zeroRate(t);
		double D = std::exp(- z * t);
		return D;
	}
}