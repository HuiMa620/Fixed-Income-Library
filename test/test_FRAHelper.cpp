#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/DepositHelper.h"
#include <iostream>
#include <iomanip>

int main()
{
	using namespace fixedincome;

	DepositHelper deposit(
		0.5, // Maturity
		0.048, // Rate
		0.5); // Accrual factor

	double D05 = deposit.impliedDiscountFactor();

	FRAHelper fra(
		0.5, // Start time
		1.0, // End time
		0.046, // rate
		0.5); // Accrual factor

	double D10 = fra.impliedDiscountFactor(D05);

	std::cout
		<< std::fixed
		<< std::setw(8)
		<< std::setprecision(6)
		<< "D(0.5): "
		<< D05
		<< "      "
		<< "D(1.0): "
		<< D10
		<< std::endl;

	return 0;

}