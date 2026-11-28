#include "fixedincome/curves/LogLinearDiscountCurve.h"
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/InterpolatedDiscountCurve.h"
#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>

int main()
{
	using namespace fixedincome;

	std::vector<double> times = {
		0.0,
		1.0,
		2.0,
		3.0
	};

	std::vector<double> zeroRates = {
		0.04, // first value 
		0.04,
		0.045,
		0.05
	};

	std::vector<double> discountFactors;
	for (std::size_t i = 0; i < times.size(); ++i)
	{
		double D = std::exp(-zeroRates[i] * times[i]);
		discountFactors.push_back(D);
	}


	InterpolatedDiscountCurve linearDiscountCurve(
		times,
		discountFactors);

	ZeroCurve linearZeroRates(
		times, 
		zeroRates);

	LogLinearDiscountCurve linearLogDiscountCurve(
		times,
		discountFactors);

	std::vector<double> test_t = {
		0.0,
		0.5,
		1.0,
		1.5,
		2.0,
		2.5,
		3.0
	};

	for (const double t : test_t)
	{
		double linearD = linearDiscountCurve.discount(t);
		double linearZ = linearZeroRates.discount(t);
		double linearlogD = linearLogDiscountCurve.discount(t);

		std::cout
			<< std::fixed
			<< "t: "
			<< std::setw(3)
			<< std::setprecision(2)
			<< t
			<< "      "
			<< "Linear D: "
			<< std::setw(8)
			<< std::setprecision(6)
			<< linearD
			<< "      "
			<< "Linear Z: "
			<< std::setprecision(6)
			<< linearZ
			<< "      "
			<< "Linear logD: "
			<< std::setw(8)
			<< std::setprecision(6)
			<< linearlogD
			<< std::endl;
	}

	return 0;

}