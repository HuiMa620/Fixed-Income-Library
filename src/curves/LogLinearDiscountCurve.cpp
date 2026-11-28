#include "fixedincome/curves/LogLinearDiscountCurve.h"
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/numerical/LinearInterpolator.h"
#include <iostream>
#include <vector>
#include <cmath>

namespace fixedincome
{
	std::vector<double> LogLinearDiscountCurve::logTransform(
		const std::vector<double>& discountFactors)
	{
		std::vector<double> logDiscountFactors;

		for (double discountFactor : discountFactors)
		{
			if (discountFactor <= 0.0)
			{
				throw std::invalid_argument(
					"Discount factors must be positive.");
			}

			double logD = std::log(discountFactor);
			logDiscountFactors.push_back(logD);
		}

		return logDiscountFactors;
	}

	LogLinearDiscountCurve::LogLinearDiscountCurve(
		const std::vector<double>& times,
		const std::vector<double>& discountFactors)
		: interpolator_(
			times,
			logTransform(discountFactors))
	{

	}

	double LogLinearDiscountCurve::discount(double t) const
	{
		double logD =
			interpolator_.interpolate(t);

		return std::exp(logD);
	}

}