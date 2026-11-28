#include "fixedincome/cashflows/CashFlow.h"
#include "fixedincome/core/Date.h"
#include "fixedincome/core/Thirty360.h"
#include "fixedincome/cashflows/FixedRateCoupon.h"
#include <iostream>

int main()
{
	using namespace fixedincome;

	Date accrualStartDate(2026, 1, 15);
	Date accrualEndDate(2026, 7, 15);
	Date paymentDate(2026, 7, 15);
	double notional = 1000.0;
	double couponRate = 0.05;
	Thirty360 dayCount;

	FixedRateCoupon FRC(
		notional, 
		couponRate, 
		accrualStartDate, 
		accrualEndDate, 
		paymentDate, 
		dayCount);

	std::cout
		<< "Notional: "
		<< FRC.notional()
		<< std::endl;

	std::cout
		<< "Coupon rate: "
		<< FRC.couponRate()
		<< std::endl;

	std::cout
		<< "Accrual start: "
		<< FRC.accrualStartDate().toString()
		<< std::endl;

	std::cout
		<< "Accrual end: "
		<< FRC.accrualEndDate().toString()
		<< std::endl;

	std::cout
		<< "Payment date: "
		<< FRC.paymentDate().toString()
		<< std::endl;

	std::cout
		<< "Accrual factor: "
		<< FRC.accrualFactor()
		<< std::endl;

	std::cout
		<< "Coupon amount: "
		<< FRC.amount()
		<< std::endl;

	return 0;

}