#include "fixedincome/market/FRAHelper.h"
#include <cmath>
#include <stdexcept>

namespace fixedincome
{
	FRAHelper::FRAHelper(
		double startTime,
		double endTime,
		double rate,
		double accrualFactor)
		: startTime_(startTime),
		endTime_(endTime),
		rate_(rate),
		accrualFactor_(accrualFactor)
	{
		if (startTime < 0)
		{
			throw std::invalid_argument(
				"startTime must be non-negative.");
		}

		if (endTime <= startTime)
		{
			throw std::invalid_argument(
				"endTime must be greater than startTime.");
		}

		if (accrualFactor <= 0)
		{
			throw std::invalid_argument(
				"Accrual factor must be positive.");
		}

	}

	double FRAHelper::startTime() const
	{
		return startTime_;
	}

	double FRAHelper::endTime() const
	{
		return endTime_;
	}

	double FRAHelper::rate() const
	{
		return rate_;
	}

	double FRAHelper::accrualFactor() const
	{
		return accrualFactor_;
	}

	double FRAHelper::impliedDiscountFactor(double startDiscountFactor) const
	{
		double denominator = 1.0 + rate_ * accrualFactor_;

		if (denominator <= 0)
		{
			throw std::invalid_argument(
				"Invalid values.");
		}

		if (startDiscountFactor <= 0)
		{
			throw std::invalid_argument(
				"Invalid startDiscountFactor.");
		}

		return startDiscountFactor / denominator;
	}

}