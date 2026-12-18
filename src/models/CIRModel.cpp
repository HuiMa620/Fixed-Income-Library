#include "fixedincome/models/CIRModel.h"
#include <cmath>
#include <vector>
#include <stdexcept>

namespace fixedincome
{
	CIRModel::CIRModel(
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

		if (theta_ <= 0.0 || !std::isfinite(theta_))
		{
			throw std::invalid_argument(
				"theta must be positive and finite.");
		}

		if (sigma_ < 0.0 || !std::isfinite(sigma_))
		{
			throw std::invalid_argument(
				"sigma must be nonnegative and finite.");
		}
	}


	double CIRModel::expectedShortRate(
		double r0,
		double t) const
	{
		if (t < 0.0 || !std::isfinite(t))
		{
			throw std::invalid_argument(
				"t must be nonnegative and finite.");
		}

		if (r0 < 0.0 || !std::isfinite(r0))
		{
			throw std::invalid_argument(
				"r0 cannot be negative and finite.");
		}

		return theta_ + (r0 - theta_) * std::exp(-kappa_ * t);
	}


	double CIRModel::shortRateVariance(
		double r0,
		double t) const
	{
		if (t < 0.0 || !std::isfinite(t))
		{
			throw std::invalid_argument(
				"t must be nonnegative and finite.");
		}

		if (r0 < 0.0 || !std::isfinite(r0))
		{
			throw std::invalid_argument(
				"r0 cannot be negative and finite.");
		}

		return r0 * sigma_ * sigma_ * (std::exp(-kappa_ * t) - std::exp(-2 * kappa_ * t)) / kappa_
			+ theta_ * sigma_ * sigma_ * (1 - std::exp(- kappa_ * t)) * (1 - std::exp(- kappa_ * t)) / (2 * kappa_);
	}


	double CIRModel::zeroCouponBondPrice(
		double t,
		double T,
		double rt) const
	{
		if (t < 0.0 || !std::isfinite(t))
		{
			throw std::invalid_argument(
				"t must be nonnegative and finite.");
		}

		if (T < t)
		{
			throw std::invalid_argument(
				"T cannot be smaller than t.");
		}

		if (!std::isfinite(T))
		{
			throw std::invalid_argument(
				"T must be finite.");
		}

		if (!std::isfinite(rt) || rt < 0.0)
		{
			throw std::invalid_argument(
				"rt must be nonnegative and finite.");
		}

		double tau = T - t;
		double gamma = std::sqrt(kappa_ * kappa_ + 2 * sigma_ * sigma_);

		if (sigma_ == 0.0)
		{
			double B = -std::expm1(-kappa_ * tau) / kappa_;

			return std::exp(
				-theta_ * tau - (rt - theta_) * B);
		}

		double q = std::exp(-gamma * tau);

		double B = 2 * (1 - q) / ((gamma + kappa_) * (1 - q) + 2 * gamma * q);

		double lnA = 2 * kappa_ * theta_ * (std::log(2 * gamma) + (kappa_ - gamma) * tau / 2 - std::log((gamma + kappa_) * (1 - q) + 2 * gamma * q)) / (sigma_ * sigma_);

		double price = std::exp(lnA - B * rt);

		return price;
	}
}