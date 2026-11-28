#include "fixedincome/curves/DiscountCurve.h"
#include <vector>
#include <cmath>
#include <stdexcept>

namespace fixedincome
{
	double DiscountCurve::zeroRate(double t) const
	{
		if (t <= 0.0)
		{
			throw std::invalid_argument(
				"Time must be positive.");
		}

		double D = discount(t);

		if (D <= 0.0)
		{
			throw std::runtime_error(
				"Discount factor must be positive.");
		}

		return -std::log(D) / t;
	}

	double DiscountCurve::forwardRate(
		double t1, 
		double t2) const
	{
		if (t2 <= t1)
		{
			throw std::invalid_argument(
				"t2 must be bigger than t1.");
		}

		double D1 = discount(t1);
		double D2 = discount(t2);

		if (D1 <= 0 || D2 <= 0)
		{
			throw std::invalid_argument(
				"Discount factors must be positive.");
		}

		double f = (std::log(D1) - std::log(D2)) / (t2 - t1);

		return f;

	}
}