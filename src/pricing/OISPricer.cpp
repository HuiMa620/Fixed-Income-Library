#include "fixedincome/pricing/OISPricer.h"
#include "fixedincome/instruments/OvernightIndexSwap.h"
#include <vector>
#include <stdexcept>

namespace fixedincome
{
	double OISPricer::annuity(
		const OvernightIndexSwap& swap,
		const DiscountCurve& curve)
	{
		const auto& accrualFactors = swap.accrualFactors();
		const auto& paymentTimes = swap.paymentTimes();

		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"swap paymentTimes cannot be empty.");
		}

		if (paymentTimes.size() != accrualFactors.size())
		{
			throw std::invalid_argument(
				"paymentTimes and accrualFactors must have the same size.");
		}

		double A = 0.0;
		for (std::size_t i = 0; i < paymentTimes.size(); ++i)
		{
			A += accrualFactors[i] * curve.discount(paymentTimes[i]);
		}

		return A;
	}


	double OISPricer::fixedLegPV(
		const OvernightIndexSwap& swap,
		const DiscountCurve& curve)
	{
		double A = OISPricer::annuity(swap, curve);
		double K = swap.fixedRate();
		double N = swap.notional();
		double PV = N * K * A;
		
		return PV;
	}

	double OISPricer::floatingLegPV(
		const OvernightIndexSwap& swap,
		const DiscountCurve& curve)
	{
		double N = swap.notional();
		const auto& paymentTimes = swap.paymentTimes();
		double Tn = paymentTimes.back();
		double DTn = curve.discount(Tn);
		double PV = N * (1 - DTn);

		return PV;
	}

	double OISPricer::parRate(
		const OvernightIndexSwap& swap,
		const DiscountCurve& curve)
	{
		double A = OISPricer::annuity(swap, curve);
		const auto& paymentTimes = swap.paymentTimes();
		double Tn = paymentTimes.back();
		double DTn = curve.discount(Tn);
		double parK = (1 - DTn) / A;

		return parK;
	}

	double OISPricer::presentValue(
		const OvernightIndexSwap& swap,
		const DiscountCurve& curve)
	{
		double PVfixed = OISPricer::fixedLegPV(swap, curve);
		double PVfloating = OISPricer::floatingLegPV(swap, curve);
		double PV = PVfloating - PVfixed;

		return PV;
	}

}