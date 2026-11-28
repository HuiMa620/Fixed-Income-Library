#include "fixedincome/market/DepositHelper.h"
#include <iostream>
#include <iomanip>

int main()
{
	using namespace fixedincome;

	double maturity = 0.5;
	double rate = 0.04;
	double accrualFactor = 0.5;

	DepositHelper case1(maturity, rate, accrualFactor);

	double impliedD = case1.impliedDiscountFactor();

	std::cout
		<< std::fixed
		<< "Maturity: "
		<< std::setw(8)
		<< std::setprecision(8)
		<< case1.maturity()
		<< "      "
		<< "Rate: "
		<< std::setw(8)
		<< std::setprecision(8)
		<< case1.rate()
		<< "      "
		<< "Accrual factor: "
		<< std::setw(8)
		<< std::setprecision(8)
		<< case1.accrualFactor()
		<< "      "
		<< "Implied discount factor: "
		<< std::setw(8)
		<< std::setprecision(8)
		<< impliedD
		<< std::endl;

	return 0;
}