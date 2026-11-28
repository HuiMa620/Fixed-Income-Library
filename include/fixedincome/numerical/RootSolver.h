#pragma once
#include <functional>

namespace fixedincome
{
	class RootSolver
	{
	public:
		static double bisection(
			const std::function<double(double)>& function,
			double lowerBound,
			double upperBound,
			double tolerance = 1e-10,
			int maxIterations = 100);
	};
}