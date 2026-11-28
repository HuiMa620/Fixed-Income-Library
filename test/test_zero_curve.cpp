#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/InterpolatedDiscountCurve.h"
#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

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

	ZeroCurve curve(
		times,
		zeroRates);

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
		double z = curve.zeroRate(t);
		double D = curve.discount(t);

		std::cout
			<< std::fixed
			<< "t: "
			<< std::setw(6)
			<< std::setprecision(3)
			<< t
			<< "      "
			<< "z: "
			<< std::setw(8)
			<< std::setprecision(5)
			<< z
			<< "      "
			<< "D: "
			<< std::setw(8)
			<< std::setprecision(5)
			<< D
			<< std::endl;
	}

	std::cout
		<< " "
		<< std::endl;

	std::vector<double> discountFactors;

	for (std::size_t i = 0; i < times.size(); ++i)
	{
		double D = std::exp(-zeroRates[i] * times[i]);
		discountFactors.push_back(D);
	}

	InterpolatedDiscountCurve curveDF(
		times,
		discountFactors);

	for (const double t : test_t)
	{
		double linearD = curveDF.discount(t);
		double linearZ = curve.discount(t);

		std::cout
			<< std::fixed
			<< "t: "
			<< std::setw(8)
			<< std::setprecision(3)
			<< t
			<< "      "
			<< "Linear D: "
			<< std::setw(8)
			<< std::setprecision(8)
			<< linearD
			<< "      "
			<< "Linear-z D: "
			<< std::setw(8)
			<< std::setprecision(8)
			<< linearZ
			<< std::endl;

	}

	return 0;
}