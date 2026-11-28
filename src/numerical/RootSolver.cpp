#include "fixedincome/numerical/RootSolver.h"
#include <stdexcept>
#include <cmath>

namespace fixedincome
{
	double RootSolver::bisection(
		const std::function<double(double)>& function,
		double lowerBound,
		double upperBound,
		double tolerance,
		int maxIterations)
	{
		double fLower = function(lowerBound);
		double fUpper = function(upperBound);

		if (fLower * fUpper > 0.0)
		{
			throw std::invalid_argument(
				"Root is not bracketed.");
		}

		if (fUpper == 0.0)
		{
			return upperBound;
		}

		if (fLower == 0.0)
		{
			return lowerBound;
		}

		for (int iteration = 0; iteration < maxIterations; ++iteration)
		{
			double midpoint = 0.5 * (lowerBound + upperBound);
			double fMid = function(midpoint);

			if (std::abs(fMid) < tolerance)
			{
				return midpoint;
			}

			if (fMid * fUpper > 0.0)
			{
				upperBound = midpoint;
				fUpper = fMid;
			}
			else if (fMid * fLower > 0.0)
			{
				lowerBound = midpoint;
				fLower = fMid;
			}

			if (std::abs(upperBound - lowerBound) < tolerance)
			{
				return 0.5 * (lowerBound + upperBound);
			}

			
		}

		throw std::runtime_error(
			"Bisection solver failed to converge.");
	}


}