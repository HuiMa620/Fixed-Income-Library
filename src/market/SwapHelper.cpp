#include "fixedincome/market/SwapHelper.h"
#include <vector>
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	SwapHelper::SwapHelper(
		double maturity,
		double swapRate,
		const std::vector<double>& paymentTimes,
		const std::vector<double>& accrualFactors)
		: maturity_(maturity),
		swapRate_(swapRate),
		paymentTimes_(paymentTimes),
		accrualFactors_(accrualFactors)
	{
		if (maturity <= 0.0)
		{
			throw std::invalid_argument(
				"maturity must be positive.");
		}

		if (accrualFactors.empty())
		{
			throw std::invalid_argument(
				"accrualFactors cannot be empty.");
		}

		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"paymentTimes cannot be empty.");
		}

		if (accrualFactors.size() != paymentTimes.size())
		{
			throw std::invalid_argument(
				"accrualFactors and paymentTimes must have equal size.");
		}

		for (std::size_t i = 0; i + 1 < paymentTimes.size(); ++i)
		{
			if (paymentTimes[i] >= paymentTimes[i + 1])
			{
				throw std::invalid_argument(
					"Invalid paymentTimes values.");
			}
		}

		for (const double paymentTime : paymentTimes)
		{
			if (paymentTime <= 0.0)
			{
				throw std::invalid_argument(
					"Payment times must be positive.");
			}
		}

		if (std::abs(paymentTimes.back() - maturity) > 1e-12)
		{
			throw std::invalid_argument(
				"The last payment time must be equal to maturity.");
		}

		for (const double accrualFactor : accrualFactors)
		{
			if (accrualFactor <= 0.0)
			{
				throw std::invalid_argument(
					"accrual factor must be positive.");
			}
		}
	}

	double SwapHelper::maturity() const
	{
		return maturity_;
	}

	double SwapHelper::swapRate() const
	{
		return swapRate_;
	}

	const std::vector<double>& SwapHelper::paymentTimes() const
	{
		return paymentTimes_;
	}

	const std::vector<double>& SwapHelper::accrualFactors() const
	{
		return accrualFactors_;
	}

	double SwapHelper::impliedDiscountFactor(
		const std::vector<double>& previousDiscountFactors) const
	{
		if (previousDiscountFactors.size() + 1 != accrualFactors_.size())
		{
			throw std::invalid_argument(
				"previousDiscountFactors size plus 1 must be equal to accrualFactors size.");
		}

		for (const double previousDiscountFactor : previousDiscountFactors)
		{
			if (previousDiscountFactor <= 0.0)
			{
				throw std::invalid_argument(
					"Invalid previousDiscountFactor value.");
			}
		}

		double sum = 0.0;
		for (std::size_t i = 0; i < previousDiscountFactors.size(); ++i)
		{
			sum += accrualFactors_[i] * previousDiscountFactors[i];
		}

		double numerator = 1 - swapRate_ * sum;
		double denominator = 1 + swapRate_ * accrualFactors_.back();

		if (denominator <= 0.0)
		{
			throw std::invalid_argument(
				"Invalid value of 1 + swap rate * last accrual factor.");
		}

		double impliedDTn = numerator / denominator;

		if (impliedDTn <= 0.0)
		{
			throw std::runtime_error(
				"Implied discount factor must be positive.");
		}

		return impliedDTn;
	}
}