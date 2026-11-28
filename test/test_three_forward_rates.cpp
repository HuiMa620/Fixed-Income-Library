#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/curves/ZeroCurve.h"
#include "fixedincome/curves/LogLinearDiscountCurve.h"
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

	std::cout
		<< "Comparison of forward rate calculated by three curves."
		<< std::endl;

	std::cout
		<< std::fixed
		<< "Interval"
		<< std::setw(8)
		<< "               "
		<< "Linear D"
		<< std::setw(8)
		<< "      "
		<< "Linear Z"
		<< "      "
		<< "Linear logD"
		<< std::setw(8)
		<< std::endl;

	for (std::size_t i = 0; i < test_t.size() - 1; ++i)
	{
		double t1 = test_t[i];
		double t2 = test_t[i + 1];
		double fLinearD = linearDiscountCurve.forwardRate(t1, t2);
		double fLinearZeroRates = linearZeroRates.forwardRate(t1, t2);
		double fLinearLogDiscountCurve = linearLogDiscountCurve.forwardRate(t1, t2);

		std::cout
			<< std::fixed
			<< std::setw(4)
			<< std::setprecision(3)
			<< t1
			<< "  ->  "
			<< t2
			<< "      "
			<< std::setw(8)
			<< std::setprecision(6)
			<< fLinearD
			<< std::setw(8)
			<< std::setprecision(6)
			<< "      "
			<< std::setw(8)
			<< fLinearZeroRates
			<< std::setw(8)
			<< std::setprecision(6)
			<< "      "
			<< std::setw(8)
			<< fLinearLogDiscountCurve
			<< "      "
			<< std::endl;
	}

	return 0;

}