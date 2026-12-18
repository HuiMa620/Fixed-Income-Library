#include "fixedincome/instruments/ZeroCouponBondOption.h"
#include <vector>
#include <cmath>
#include <stdexcept>
#include <iomanip>

namespace fixedincome
{
	ZeroCouponBondOption::ZeroCouponBondOption(
		double notional,
		double optionExpiry,
		double bondMaturity,
		double strike,
		BondOptionType type)
		: notional_(notional),
		optionExpiry_(optionExpiry),
		bondMaturity_(bondMaturity),
		strike_(strike),
		type_(type)
	{
		if (notional_ <= 0.0 || !std::isfinite(notional_))
		{
			throw std::invalid_argument(
				"notional must be positive and finite.");
		}

		if (optionExpiry_ < 0.0 || !std::isfinite(optionExpiry_))
		{
			throw std::invalid_argument(
				"optionExpiry must be nonnegative and finite.");
		}

		if (bondMaturity_ < 0.0 || !std::isfinite(bondMaturity_))
		{
			throw std::invalid_argument(
				"bondMaturity must be nonnegative and finite.");
		}

		if (strike_ <= 0.0 || !std::isfinite(strike_))
		{
			throw std::invalid_argument(
				"strike must be positive and finite.");
		}

		if (type_ != BondOptionType::Call && type_ != BondOptionType::Put)
		{
			throw std::invalid_argument(
				"BondOptionType must be Call or Put.");
		}
	}

	double ZeroCouponBondOption::notional() const
	{
		return notional_;
	}

	double ZeroCouponBondOption::optionExpiry() const
	{
		return optionExpiry_;
	}

	double ZeroCouponBondOption::bondMaturity() const
	{
		return bondMaturity_;
	}

	double ZeroCouponBondOption::strike() const
	{
		return strike_;
	}

	BondOptionType ZeroCouponBondOption::type() const
	{
		return type_;
	}


}