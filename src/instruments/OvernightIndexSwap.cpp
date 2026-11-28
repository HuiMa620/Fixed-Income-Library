#include "fixedincome/instruments/OvernightIndexSwap.h"
#include <vector>
#include <stdexcept>

namespace fixedincome
{
	OvernightIndexSwap::OvernightIndexSwap(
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
				"notional value must be positive.");
		}

		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"paymentTimes cannot be empty.");
		}

		if (paymentTimes.size() != accrualFactors.size())
		{
			throw std::invalid_argument(
				"paymentTimes and accrualFactors must have the same size.");
		}

		for (std::size_t i = 0; i < paymentTimes.size(); ++i)
		{
			if (paymentTimes[i] <= 0.0 || accrualFactors[i] <= 0.0)
			{
				throw std::invalid_argument(
					"paymentTimes and accrualFactors must be positive.");
			}
		}

		for (std::size_t i = 0; i + 1 < paymentTimes.size(); ++i)
		{
			if (paymentTimes[i] >= paymentTimes[i + 1])
			{
				throw std::invalid_argument(
					"paymentTimes must be ascending.");
			}
		}

	}


	double OvernightIndexSwap::notional() const
	{
		return notional_;
	}

	double OvernightIndexSwap::fixedRate() const
	{
		return fixedRate_;
	}

	const std::vector<double>& OvernightIndexSwap::paymentTimes() const
	{
		return paymentTimes_;
	}

	const std::vector<double>& OvernightIndexSwap::accrualFactors() const
	{
		return accrualFactors_;
	}

	double OvernightIndexSwap::maturity() const
	{
		const auto& paymentTimes = OvernightIndexSwap::paymentTimes();
		return paymentTimes.back();
	}

}