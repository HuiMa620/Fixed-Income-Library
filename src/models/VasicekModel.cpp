#include "fixedincome/models/VasicekModel.h"
#include <cmath>
#include <stdexcept>
#include <vector>

namespace fixedincome
{
	VasicekModel::VasicekModel(
		double kappa,
		double theta,
		double sigma)
		: kappa_(kappa),
		theta_(theta),
		sigma_(sigma)
	{
		if (kappa_ <= 0.0 || !std::isfinite(kappa_))
		{
			throw std::invalid_argument(
				"kappa must be positive and finite.");
		}

		if (!std::isfinite(theta_))
		{
			throw std::invalid_argument(
				"theta must be finite.");
		}

		if (sigma_ < 0.0 || !std::isfinite(sigma_))
		{
			throw std::invalid_argument(
				"sigma must be non-negative and finite.");
		}
	}


	double VasicekModel::expectedShortRate(
		double r0,
		double t) const
	{
		if (!std::isfinite(r0))
		{
			throw std::invalid_argument(
				"r0 must be finite.");
		}

		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"t must be non-negative and finite.");
		}

		double r = theta_ + (r0 - theta_) * std::exp(-kappa_ * t);
		return r;
	}


	double VasicekModel::shortRateVariance(double t) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"t must be nonnegative and finite.");
		}

		double nu = -sigma_ * sigma_ * std::expm1(-2.0 * kappa_ * t) / (2.0 * kappa_);
			//nu = sigma_ * sigma_ * (1 - std::exp(-2 * kappa_ * t)) / (2 * kappa_);
		return nu;
	}


	double VasicekModel::zeroCouponBondPrice(
		double t,
		double T,
		double rt) const
	{
		if (!std::isfinite(t) || !std::isfinite(T) || !std::isfinite(rt) || t < 0.0 || T < t)
		{
			throw std::invalid_argument(
				"Require finite inputs and 0 <= t <= T.");
		}

		double tau = T - t;
		double B = -std::expm1(-kappa_ * tau) / kappa_;//(1 - std::exp(-kappa_ * tau)) / kappa_;
		double lnA = (theta_ - sigma_ * sigma_ / (2 * kappa_ * kappa_)) * (B - tau)
			- sigma_ * sigma_ * B * B / (4 * kappa_);
		double A = std::exp(lnA);
		double p = A * std::exp(-B * rt);
		return p;
	}

}