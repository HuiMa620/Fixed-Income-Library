#include "fixedincome/market/DepositHelper.h"
#include <iostream>


namespace fixedincome
{
	DepositHelper::DepositHelper(
		double maturity,
		double rate,
		double accrualFactor)
		: maturity_(maturity),
		rate_(rate),
		accrualFactor_(accrualFactor)
	{
		if (maturity <= 0.0)
		{
			throw std::invalid_argument(
				"Maturity must be positive.");
		}

		if (accrualFactor <= 0.0)
		{
			throw std::invalid_argument(
				"Accrual factor must be positive.");
		}
	}

	double DepositHelper::maturity() const
	{
		return maturity_;
	}

	double DepositHelper::rate() const
	{
		return rate_;
	}

	double DepositHelper::accrualFactor() const
	{
		return accrualFactor_;
	}

	double DepositHelper::impliedDiscountFactor() const
	{
		double denominator = 1.0 + rate_ * accrualFactor_;

		if (denominator <= 0.0)
		{
			throw std::runtime_error(
				"Invalid deposit discount factor.");
		}
		
		return 1.0 / denominator;
	}

}