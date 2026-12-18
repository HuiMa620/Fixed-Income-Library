#include "fixedincome/pricing/HullWhiteBondOptionPricer.h"
#include "fixedincome/instruments/ZeroCouponBondOption.h"
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/models/HullWhiteModel.h"
#include "fixedincome/pricing/Black76.h"
#include <vector>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <algorithm>


namespace fixedincome
{
	double HullWhiteBondOptionPricer::presentValue(
		const ZeroCouponBondOption& option,
		const HullWhiteModel& model,
		const DiscountCurve& discountCurve)
	{
		double N = option.notional();
		double T = option.bondMaturity();
		double K = option.strike();
		double S = option.optionExpiry();

		if (!std::isfinite(N) || N <= 0.0)
		{
			throw std::invalid_argument(
				"notional must be finite and positive.");
		}

		if (!std::isfinite(T) || T < 0.0)
		{
			throw std::invalid_argument(
				"bondMaturity must be finite and nonnegative.");
		}

		if (!std::isfinite(K) || K < 0.0)
		{
			throw std::invalid_argument(
				"strike must be finite and positive.");
		}

		if (!std::isfinite(S) || S < 0.0)
		{
			throw std::invalid_argument(
				"optionExpiry  must be finite and positive.");
		}

		if (S > T)
		{
			throw std::invalid_argument(
				"bondMaturity must be bigger than or equal to optionExpiry.");
		}

		double sigma = model.volatility();
		double a = model.meanReversion();

		double P0T = discountCurve.discount(T);
		double P0S = discountCurve.discount(S);

		if (P0T <= 0.0 || !std::isfinite(P0T))
		{
			throw std::invalid_argument(
				"Discount factor for bond maturity must be positive and finite.");
		}

		if (P0S <= 0.0 || !std::isfinite(P0S))
		{
			throw std::invalid_argument(
				"Discount factor for option expiry must be positive and finite.");
		}

		double F = P0T / P0S;

		if (S == 0.0)
		{
			if (option.type() == BondOptionType::Call)
			{
				return N * std::max(P0T - K, 0.0);
			}
			
			return N * std::max(K - P0T, 0.0);
		}

		double v = -sigma * std::expm1(-a * (T - S)) / a * std::sqrt(-std::expm1(-2 * a * S) / (2.0 * a));

		if (v == 0.0)
		{
			double intrinsic = F - K;

			if (option.type() == BondOptionType::Call)
			{
				return N * P0S * std::max(intrinsic, 0.0);
			}

			return N * P0S * std::max(-intrinsic, 0.0);
		}

		double annualizedVol = v / std::sqrt(S);

		if (option.type() == BondOptionType::Call)
		{
			double blackPrice = Black76::callPrice(
				F,
				K,
				annualizedVol,
				S,
				P0S);

			return N * blackPrice;
		}
		else if (option.type() == BondOptionType::Put)
		{
			double blackPrice = Black76::putPrice(
				F,
				K,
				annualizedVol,
				S,
				P0S);

			return N * blackPrice;
		}
		else
		{
			throw std::invalid_argument(
				"Invalid option type.");
		}

	}
}