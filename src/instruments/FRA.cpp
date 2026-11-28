#include "fixedincome/instruments/FRA.h"
#include <stdexcept>

namespace fixedincome
{
	FRA::FRA(
		double notional,
		double startTime,
		double endTime,
		double fixedRate,
		double accrualFactor)
		: notional_(notional),
		startTime_(startTime),
		endTime_(endTime),
		fixedRate_(fixedRate),
		accrualFactor_(accrualFactor)
	{
		if (notional <= 0)
		{
			throw std::invalid_argument(
				"Invalid notional value.");
		}

		if (startTime < 0)
		{
			throw std::invalid_argument(
				"startTime cannot be negative.");
		}

		if (startTime >= endTime)
		{
			throw std::invalid_argument(
				"Invalid startTime and endTime.");
		}

		if (accrualFactor <= 0)
		{
			throw std::invalid_argument(
				"Invalid accrualFactor.");
		}
	}

	double FRA::notional() const
	{
		return notional_;
	}

	double FRA::startTime() const
	{
		return startTime_;
	}

	double FRA::endTime() const
	{
		return endTime_;
	}

	double FRA::fixedRate() const
	{
		return fixedRate_;
	}

	double FRA::accrualFactor() const
	{
		return accrualFactor_;
	}
}