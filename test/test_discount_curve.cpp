#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/InterpolatedDiscountCurve.h"
#include <iostream>
#include <iomanip>

int main()
{
	using namespace fixedincome;
	
	std::vector<double> times =
	{
		0.0,
		1.0,
		2.0,
		3.0
	};

	std::vector<double> discountFactors =
	{
		1.0,
		0.96,
		0.92,
		0.88
	};

	InterpolatedDiscountCurve curve(
		times,
		discountFactors);

	std::vector<double> t_test =
	{
		0.0,
		0.5,
		1.0,
		1.5,
		2.0,
		2.5,
		3.0
	};

	for (const double t : t_test)
	{
		double D = curve.discount(t);

		std::cout
			<< std::fixed
			<< "t: "
			<< std::setw(6)
			<< std::setprecision(2)
			<< t
			<< "      "
			<< "D: "
			<< std::setw(8)
			<< std::setprecision(3)
			<< D
			<< std::endl;
	}

	return 0;
}