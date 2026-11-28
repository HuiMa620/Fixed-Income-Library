#include "fixedincome/instruments/InterestRateSwap.h"
#include <stdexcept>
#include <vector>

namespace fixedincome
{
	InterestRateSwap::InterestRateSwap(
		double notional,
		double fixedRate,
		const std::vector<double>& paymentTimes,
		const std::vector<double>& accrualFactors)
		: notional_(notional),
		fixedRate_(fixedRate),
		paymentTimes_(paymentTimes),
		accrualFactors_(accrualFactors)
	{
		if (notional <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid notional value.");
		}

		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"paymentTimes is empty.");
		}

		for (std::size_t i = 0; i + 1 < paymentTimes.size(); ++i)
		{
			if (paymentTimes[i] >= paymentTimes[i + 1])
			{
				throw std::invalid_argument(
					"Invalid paymentTImes values.");
			}

			if (paymentTimes[i] <= 0.0 || paymentTimes[i + 1] <= 0.0)
			{
				throw std::invalid_argument(
					"Invalid paymentTImes values.");
			}
		}

		if (paymentTimes.size() != accrualFactors.size())
		{
			throw std::invalid_argument(
				"paymentTimes and accrualFactors must have the same size.");
		}

		for (std::size_t i = 0; i < accrualFactors.size(); ++i)
		{
			if (accrualFactors[i] <= 0.0)
			{
				throw std::invalid_argument(
					"Invalid accrualFactors values.");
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