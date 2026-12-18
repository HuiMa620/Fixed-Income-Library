#pragma once

namespace fixedincome
{
	class CIRModel
	{
	public:
		CIRModel(
			double kappa,
			double theta,
			double sigma);

		double expectedShortRate(
			double r0,
			double t) const;

		double shortRateVariance(
			double r0,
			double t) const;

		double zeroCouponBondPrice(
			double t,
			double T,
			double rt) const;

	private:
		double kappa_;
		double theta_;
		double sigma_;
	};
}