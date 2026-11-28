#include "fixedincome/numerical/RootSolver.h"
#include <iostream>

int main()
{
	using namespace fixedincome;
	double lowerBound = 0.0;
	double upperBound = 2.0;
	double root = 0;
	std::function<double(double)> f =
		[](double x)
		{
			return x * x - 2.0;
		};

	//bisection is static member function of a class. Need :: to use it
	//pointer->function()
	//object.function()
	root = RootSolver::bisection(f, lowerBound, upperBound);

	std::cout
		<< "Root: "
		<< root
		<< std::endl;

	return 0;
}

