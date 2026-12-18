#pragma once

namespace fixedincome
{
	class VasicekModel
	{
	public:
		VasicekModel(
			double kappa,
			double theta,
			double sigma);

		double expectedShortRate(
			double r0,
			double t) const;

		double shortRateVariance(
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