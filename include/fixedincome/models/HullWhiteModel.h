#pragma once
#include "fixedincome/curves/DiscountCurve.h"

namespace fixedincome
{
	class HullWhiteModel
	{
	public:
		HullWhiteModel(
			double a,
			double sigma,
			const DiscountCurve& discountCurve);

		double instantaneousForward(double t) const;

		double theta(double t) const;

		double phi(double t) const;

		double expectedShortRate(double t) const;

		double shortRateVariance(double t) const;

		double zeroCouponBondPrice(
			double t,
			double T,
			double rt) const;

		double meanReversion() const;

		double volatility() const;

	private:
		double a_;
		double sigma_;
		const DiscountCurve& discountCurve_;
	};
}