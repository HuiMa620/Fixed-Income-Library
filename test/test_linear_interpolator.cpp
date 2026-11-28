#include "fixedincome/numerical/LinearInterpolator.h"
#include <iostream>
#include <iomanip>

int main()
{
	using namespace fixedincome;
	std::vector<double> xValues =
	{
		1.0,
		2.0,
		3.0
	};

	std::vector<double> yValues =
	{
		0.04,
		0.042,
		0.046
	};

	LinearInterpolator interpolator(xValues, yValues);

	std::vector<double> x_test = {
		1.0,
		1.5,
		2.0,
		2.5,
		3.0
	};

	for (std::size_t i = 0; i < x_test.size(); ++i)
	{
		double x = x_test[i];
		double y = interpolator.interpolate(x);

		std::cout
			<< std::fixed
			<< "x: "
			<< std::setw(6) 
			<< std::setprecision(2) 
			<< x
			<< "      "
			<< "y: "
			<< std::setw(8) 
			<< std::setprecision(3) 
			<< y
			<< std::endl;
	}
}