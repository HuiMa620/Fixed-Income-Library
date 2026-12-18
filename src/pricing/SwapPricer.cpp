#include "fixedincome/pricing/SwapPricer.h"
#include "fixedincome/curves/DiscountCurve.h"
#include <stdexcept>

namespace fixedincome
{
	double SwapPricer::annuity(
		const InterestRateSwap& swap,
		const DiscountCurve& curve)
	{
		const auto& paymentTimes = swap.paymentTimes();
		const auto& accrualFactors = swap.accrualFactors();
		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"Invalid paymentTimes of swap.");
		}

		if (paymentTimes.size() != accrualFactors.size())
		{
			throw std::invalid_argument(
				"paymentTimes and accrualFactors must have the same size in swap.");
		}

		double A = 0.0;
		for (std::size_t i = 0; i < paymentTimes.size(); ++i)
		{
			A += accrualFactors[i] * curve.discount(paymentTimes[i]);
		}

		return A;
	}


	double SwapPricer::fixedLegPV(
		const InterestRateSwap& swap,
		const DiscountCurve& curve)
	{
		double A = SwapPricer::annuity(swap, curve);
		double K = swap.fixedRate();
		double N = swap.notional();
		double PV = N * K * A;
		return PV;
	}


	double SwapPricer::floatingLegPV(
		const InterestRateSwap& swap,
		const DiscountCurve& curve)
	{
		/*
		double N = swap.notional();
		const auto& paymentTimes = swap.paymentTimes();
		double Tn = swap.maturity();
		double DTn = curve.discount(Tn);
		double PV = N * (1 - DTn);
		return PV;
		*/

		return SwapPricer::floatingLegPV(swap, curve, curve);
	}

	double SwapPricer::floatingLegPV(
		const InterestRateSwap& swap,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve)
	{
		double N = swap.notional();
		const auto& paymentTimes = swap.paymentTimes();
		const auto& accrualFactors = swap.accrualFactors();
		double PV = 0.0;
		for (std::size_t i = 0; i < paymentTimes.size(); ++i)
		{
			double endTime = paymentTimes[i];
			double startTime = swap.startTime();

			if (i != 0)
			{
				startTime = paymentTimes[i - 1];
			}

			double DPstart = projectionCurve.discount(startTime);
			double DPend = projectionCurve.discount(endTime);

			double Fi = (DPstart / DPend - 1.0) / accrualFactors[i];
			double Ti = paymentTimes[i];
			double DTi = discountCurve.discount(Ti);
			PV += N * accrualFactors[i] * Fi * DTi;
		}
		
		return PV;
	}

	double SwapPricer::parRate(
		const InterestRateSwap& swap,
		const DiscountCurve& curve)
	{
		/*
		double A = SwapPricer::annuity(swap, curve);
		const auto& paymentTimes = swap.paymentTimes();
		double Tn = swap.maturity();
		double DTn = curve.discount(Tn);
		double parR = (1 - DTn) / A;
		return parR;
		*/
		return SwapPricer::parRate(swap, curve, curve);
	}

	double SwapPricer::parRate(
		const InterestRateSwap& swap,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve)
	{
		double N = swap.notional();
		double A = SwapPricer::annuity(swap, discountCurve);
		double PVfloating = SwapPricer::floatingLegPV(
			swap, 
			discountCurve, 
			projectionCurve);

		double parR = PVfloating / (N * A);

		return parR;
	}

	double SwapPricer::presentValue(
		const InterestRateSwap& swap,
		const DiscountCurve& curve)
	{
		/*
		double PVfixed = SwapPricer::fixedLegPV(swap, curve);
		double PVfloating = SwapPricer::floatingLegPV(swap, curve);
		return PVfloating - PVfixed;
		*/
		return SwapPricer::presentValue(swap, curve, curve);
	}

	double SwapPricer::presentValue(
		const InterestRateSwap& swap,
		const DiscountCurve& discountCurve,
		const DiscountCurve& projectionCurve)
	{
		double PVfixed = SwapPricer::fixedLegPV(
			swap,
			discountCurve);

		double PVfloating = SwapPricer::floatingLegPV(
			swap,
			discountCurve,
			projectionCurve);

		return PVfloating - PVfixed;
	}

}