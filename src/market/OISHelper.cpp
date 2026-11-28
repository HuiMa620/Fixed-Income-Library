#include "fixedincome/market/OISHelper.h"
#include <vector>
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	OISHelper::OISHelper(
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
				"Maturity must be positive.");
		}

		if (paymentTimes.empty())
		{
			throw std::invalid_argument(
				"paymentTimes cannot be empty.");
		}

		for (std::size_t i = 0; i + 1 < paymentTimes.size(); ++i)
		{
			if (paymentTimes[i] >= paymentTimes[i + 1])
			{
				throw std::invalid_argument(
					"paymentTimes must be ascending.");
			}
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

		if (std::abs(paymentTimes.back() - maturity) > 1e-12)
		{
			throw std::invalid_argument(
				"maturity is not equal to the last element of paymentTimes.");
		}
	}

	double OISHelper::maturity() const
	{
		return maturity_;
	}

	double OISHelper::swapRate() const
	{
		return swapRate_;
	}

	const std::vector<double>&  OISHelper::paymentTimes() const
	{
		return paymentTimes_;
	}

	const std::vector<double>& OISHelper::accrualFactors() const
	{
		return accrualFactors_;
	}

	double OISHelper::impliedDiscountFactor(
		const std::vector<double>& previousDiscountFactors) const
	{
		if (previousDiscountFactors.size() + 1 != accrualFactors_.size())
		{
			throw std::invalid_argument(
				"previousDiscountFactors have incorrrect size.");
		}

		for (const double previousDiscountFactor : previousDiscountFactors)
		{
			if (previousDiscountFactor <= 0.0)
			{
				throw std::invalid_argument(
					"previousDiscountFactors must be positive.");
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