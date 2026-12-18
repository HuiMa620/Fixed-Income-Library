#include "fixedincome/volatility/ImpliedVolatilitySolver.h"
#include "fixedincome/pricing/Black76.h"
#include "fixedincome/pricing/Bachelier.h"
#include "fixedincome/numerical/RootSolver.h"
#include <cmath>
#include <stdexcept>
#include <vector>
#include <algorithm>

namespace fixedincome
{
	double ImpliedVolatilitySolver::solve(
		double marketPrice,
		double forward,
		double strike,
		double expiry,
		double discountFactor,
		VolatilityModel model,
		OptionTypeIV type)
	{
		validateInputs(
			marketPrice,
			forward,
			strike,
			expiry,
			discountFactor,
			model,
			type);

		if (expiry == 0.0)
		{
			throw std::invalid_argument(
				"Implied volatility is not unique at expiry.");
		}

		double intrinsicValue = discountFactor * (
			type == OptionTypeIV::Call 
			? std::max(forward - strike, 0.0) 
			: std::max(strike - forward, 0.0));

		if (marketPrice < intrinsicValue)
		{
			throw std::invalid_argument(
				"Market price is below intrinsic value.");
		}

		if (marketPrice == intrinsicValue)
		{
			return 0.0;
		}

		if (model == VolatilityModel::Black76)
		{
			double upperPrice = discountFactor *
				(type == OptionTypeIV::Call ? forward : strike);

			if (marketPrice >= upperPrice)
			{
				throw std::invalid_argument(
					"No finite Black implied volatility exists.");
			}
		}

		double lowerVol = 0.0;

		double upperVol =
			model == VolatilityModel::Black76 ? 0.2 : 0.01;

		auto priceError = [=](double sigma) -> double
			{
				double modelPrice = 0.0;

				if (model == VolatilityModel::Black76)
				{
					if (type == OptionTypeIV::Call)
					{
						modelPrice = Black76::callPrice(
							forward, strike, sigma, expiry, discountFactor);
					}
					else
					{
						modelPrice = Black76::putPrice(
							forward, strike, sigma, expiry, discountFactor);
					}

				}
				else
				{
					if (type == OptionTypeIV::Call)
					{
						modelPrice = Bachelier::callPrice(
							forward, strike, sigma, expiry, discountFactor);
					}
					else
					{
						modelPrice = Bachelier::putPrice(
							forward, strike, sigma, expiry, discountFactor);
					}
				}

				return modelPrice - marketPrice;
			};

		while (priceError(upperVol) < 0.0)
		{
			upperVol *= 2.0;

			if (!std::isfinite(upperVol))
			{
				throw std::runtime_error(
					"Failed to bracket implied volatility.");
			}
		}

		return RootSolver::bisection(
			priceError,
			lowerVol,
			upperVol,
			1e-12,
			200);
	}

	

	void ImpliedVolatilitySolver::validateInputs(
		double marketPrice,
		double forward,
		double strike,
		double expiry,
		double discountFactor,
		VolatilityModel model,
		OptionTypeIV type)
	{
		if (marketPrice < 0.0 || !std::isfinite(marketPrice))
		{
			throw std::invalid_argument(
				"Invalid marketPrice value.");
		}

		if (!std::isfinite(forward))
		{
			throw std::invalid_argument(
				"forward must be finite.");
		}

		if (model == VolatilityModel::Black76 && forward <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid forward value.");
		}

		if (model == VolatilityModel::Black76 && strike <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid strike value.");
		}

		if (!std::isfinite(strike))
		{
			throw std::invalid_argument(
				"strike must be finite.");
		}

		if (expiry < 0.0 || !std::isfinite(expiry))
		{
			throw std::invalid_argument(
				"expiry must be non-negative and finite.");
		}

		if (discountFactor <= 0.0 || !std::isfinite(discountFactor))
		{
			throw std::invalid_argument(
				"discountFactor must be positive and finite.");
		}

		if (model != VolatilityModel::Black76 && model != VolatilityModel::Bachelier)
		{
			throw std::invalid_argument(
				"Invalid model type.");
		}

		if (type != OptionTypeIV::Call && type != OptionTypeIV::Put)
		{
			throw std::invalid_argument(
				"Invalid OptionType.");
		}
	}

}