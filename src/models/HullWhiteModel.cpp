#include "fixedincome/models/HullWhiteModel.h"
#include "fixedincome/curves/DiscountCurve.h"
#include <cmath>
#include <stdexcept>
#include <vector>

namespace fixedincome
{
	HullWhiteModel::HullWhiteModel(
		double a,
		double sigma,
		const DiscountCurve& discountCurve)
		: a_(a),
		sigma_(sigma),
		discountCurve_(discountCurve)
	{
		if (!std::isfinite(a_) || a_ <= 0.0)
		{
			throw std::invalid_argument(
				"Mean-reversion speed a must be positive and finite.");
		}

		if (!std::isfinite(sigma_) || sigma_ < 0.0)
		{
			throw std::invalid_argument(
				"Short-rate volatility must be nonnegative and finite.");
		}
	}


	double HullWhiteModel::instantaneousForward(double t) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time.");
		}

		double h = 1e-4;

		if (t < h)
		{
			double f = -(
				std::log(discountCurve_.discount(t + h))
				- std::log(discountCurve_.discount(t))
				) / h;
			return f;
		}

		double f = -(
			std::log(discountCurve_.discount(t + h))
			- std::log(discountCurve_.discount(t - h))
			) / (2.0 * h);
		
		return f;

	}


	double HullWhiteModel::theta(double t) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time.");
		}

		double h = 1e-4;

		double derivative;

		if (t < h)
		{
			derivative = (phi(t + h) - phi(t)) / h;
		}
		else
		{
			derivative = (phi(t + h) - phi(t - h)) / (2.0 * h);
		}

		double result = derivative + a_ * phi(t);

		return result;
	}


	double HullWhiteModel::phi(double t) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time.");
		}

		double result = instantaneousForward(t)
			+ sigma_ * sigma_ * std::expm1(-a_ * t) * std::expm1(-a_ * t) / (2.0 * a_ * a_);
		return result;
	}


	double HullWhiteModel::expectedShortRate(double t) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time.");
		}

		return phi(t);
	}


	double HullWhiteModel::shortRateVariance(double t) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time.");
		}

		double result = -sigma_ * sigma_ * std::expm1(-2 * a_ * t) / (2 * a_);
		return result;
	}


	double HullWhiteModel::zeroCouponBondPrice(
		double t,
		double T,
		double rt) const
	{
		if (!std::isfinite(t) || t < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time.");
		}

		if (!std::isfinite(T) || T < 0.0)
		{
			throw std::invalid_argument(
				"Invalid time T.");
		}

		if (T < t)
		{
			throw std::invalid_argument(
				"T cannot be smaller than t.");
		}

		if (!std::isfinite(rt))
		{
			throw std::invalid_argument(
				"rt must be finite.");
		}

		if (T == t)
		{
			return 1.0;
		}

		double P0T = discountCurve_.discount(T);
		double P0t = discountCurve_.discount(t);

		if (!std::isfinite(P0T) || P0T <= 0.0 || !std::isfinite(P0t) || P0t <= 0.0)
		{
			throw std::runtime_error(
				"Invalid discount factor.");
		}

		double B = -std::expm1(-a_ * (T - t)) / a_;
		double f = instantaneousForward(t);
		double volatilityCorrection = sigma_ * sigma_ * std::expm1(-2.0 * a_ * t) * B * B / (4.0 * a_);
		double PtT = P0T / P0t * std::exp(B * f + volatilityCorrection - B * rt);
		
		return PtT;
	}

	double HullWhiteModel::meanReversion() const
	{
		return a_;
	}

	double HullWhiteModel::volatility() const
	{
		return sigma_;
	}


}