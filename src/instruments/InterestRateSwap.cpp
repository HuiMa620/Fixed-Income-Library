#include "fixedincome/instruments/InterestRateSwap.h"
#include <stdexcept>
#include <vector>
#include <cmath>

namespace fixedincome
{
	InterestRateSwap::InterestRateSwap(
		double notional,
		double fixedRate,
		const std::vector<double>& paymentTimes,
		const std::vector<double>& accrualFactors)
		: InterestRateSwap(
			notional,
			fixedRate,
			0.0,
			paymentTimes,
			accrualFactors)
	{
		
	}



	InterestRateSwap::InterestRateSwap(
		double notional,
		double fixedRate,
		double startTime,
		const std::vector<double>& paymentTimes,
		const std::vector<double>& accrualFactors)
		: notional_(notional),
		fixedRate_(fixedRate),
		startTime_(startTime),
		paymentTimes_(paymentTimes),
		accrualFactors_(accrualFactors)
	{
		if (notional <= 0.0 || !std::isfinite(notional))
		{
			throw std::invalid_argument(
				"Invalid notional value.");
		}

		if (startTime < 0.0 || !std::isfinite(startTime))
		{
			throw std::invalid_argument(
				"startTime must be nonnegative and finite.");
		}

		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"paymentTimes is empty.");
		}

		if (!std::isfinite(fixedRate))
		{
			throw std::invalid_argument(
				"fixedRate must be finite.");
		}

		if (startTime >= paymentTimes.front())
		{
			throw std::invalid_argument(
				"startTime must be earlier than the first payment time.");
		}

		for (std::size_t i = 0; i < paymentTimes.size(); ++i)
		{
			if (paymentTimes[i] <= 0.0 || !std::isfinite(paymentTimes[i]))
			{
				throw std::invalid_argument(
					"Payment times must be positive and finite.");
			}

			if (i > 0 && paymentTimes[i] <= paymentTimes[i - 1])
			{
				throw std::invalid_argument(
					"Payment times must be strictly increasing.");
			}
		}

		if (paymentTimes.size() != accrualFactors.size())
		{
			throw std::invalid_argument(
				"paymentTimes and accrualFactors must have the same size.");
		}

		for (std::size_t i = 0; i < accrualFactors.size(); ++i)
		{
			if (accrualFactors[i] <= 0.0 || !std::isfinite(accrualFactors[i]))
			{
				throw std::invalid_argument(
					"accrualFactors must be positive and finite.");
			}
		}
	}



	double InterestRateSwap::notional() const
	{
		return notional_;
	}

	double InterestRateSwap::fixedRate() const
	{
		return fixedRate_;
	}

	double InterestRateSwap::startTime() const
	{
		return startTime_;
	}

	const std::vector<double>& InterestRateSwap::paymentTimes() const
	{
		return paymentTimes_;
	}

	const std::vector<double>& InterestRateSwap::accrualFactors() const
	{
		return accrualFactors_;
	}

	double InterestRateSwap::maturity() const
	{
		return paymentTimes_.back();
	}

}