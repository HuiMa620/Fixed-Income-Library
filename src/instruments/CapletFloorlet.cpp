#include "fixedincome/instruments/CapletFloorlet.h"
#include <cmath>
#include <stdexcept>

namespace fixedincome
{
	CapletFloorlet::CapletFloorlet(
		double notional,
		double startTime,
		double endTime,
		double strike,
		double accrualFactor,
		OptionType type)
		: notional_(notional),
		startTime_(startTime),
		endTime_(endTime),
		strike_(strike),
		accrualFactor_(accrualFactor),
		type_(type)
	{
		if (notional_ <= 0.0 || !std::isfinite(notional_))
		{
			throw std::invalid_argument(
				"notional muse be positive and finite.");
		}

		if (startTime_ >= endTime_)
		{
			throw std::invalid_argument(
				"startTime must be smaller than endTime.");
		}

		if (startTime_ < 0.0 )
		{
			throw std::invalid_argument(
				"startTime cannot be negative.");
		}

		if (!std::isfinite(startTime_) || !std::isfinite(endTime_))
		{
			throw std::invalid_argument(
				"startTime and endTime must be finite.");
		}

		if (strike_ <= 0.0 || !std::isfinite(strike_))
		{
			throw std::invalid_argument(
				"strike must be positive and finite.");
		}

		if (accrualFactor_ <= 0.0 || !std::isfinite(accrualFactor_))
		{
			throw std::invalid_argument(
				"accrualFactor must be positive and finite.");
		}

		if (type_ != OptionType::Floorlet && type_ != OptionType::Caplet)
		{
			throw std::invalid_argument(
				"Optiontype must be Caplet or Floorlet.");
		}

	}

	double CapletFloorlet::notional() const
	{
		return notional_;
	}

	double CapletFloorlet::startTime() const
	{
		return startTime_;
	}
	double CapletFloorlet::endTime() const
	{
		return endTime_;
	}

	double CapletFloorlet::strike() const
	{
		return strike_;
	}

	double CapletFloorlet::accrualFactor() const
	{
		return accrualFactor_;
	}

	OptionType CapletFloorlet::type() const
	{
		return type_;
	}

}