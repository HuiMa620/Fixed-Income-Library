#include "fixedincome/pricing/FRAPricer.h"
#include "fixedincome/instruments/FRA.h"

namespace fixedincome
{
	double FRAPricer::forwardRate(
		const FRA& fra,
		const DiscountCurve& curve)
	{
		double startTime = fra.startTime();
		double endTime = fra.endTime();

		double D1 = curve.discount(startTime);
		double D2 = curve.discount(endTime);

		double f = (D1 / D2 - 1) / fra.accrualFactor();

		return f;
	}


	double FRAPricer::presentValue(
		const FRA& fra,
		const DiscountCurve& curve)
	{
		double f = FRAPricer::forwardRate(fra, curve);
		double D2 = curve.discount(fra.endTime());
		double PV = fra.notional() 
			* fra.accrualFactor() 
			* (f - fra.fixedRate()) * D2;

		return PV;
	}
}