#include "fixedincome/instruments/FixedRateBond.h"
#include "fixedincome/core/Date.h"
#include "fixedincome/core/Schedule.h"
#include "fixedincome/core/WeekendOnlyCalendar.h"
#include "fixedincome/core/Thirty360.h"

#include <iostream>

int main()
{
	using namespace fixedincome;

	Date effectiveDate(2026, 1, 15);
	Date maturityDate(2028, 1, 15);

	WeekendOnlyCalendar calendar;
	Thirty360 dayCount;

	Schedule schedule(
		effectiveDate,
		maturityDate,
		Frequency::SemiAnnual,
		calendar,
		BusinessDayConvention::Following,
		false,
		DateGenerationRule::Forward);

	double notional = 1000.0;
	double couponRate = 0.05;

	FixedRateBond bond(
		notional,
		couponRate,
		schedule,
		dayCount);

	std::cout
		<< "Notional: "
		<< bond.notional()
		<< std::endl;

	std::cout
		<< "Coupon rate: "
		<< bond.couponRate()
		<< std::endl;

	// use a read-only reference to access the vector bond.cashFlows(). Not to make a copy.
	const std::vector<std::shared_ptr<CashFlow>>& cashFlows = bond.cashFlows();
	std::cout
		<< "Number of cash flows: "
		<< cashFlows.size()
		<< std::endl;

	// for (const std::shared_ptr<CashFlow>& cashFlow : cashFlows)
	for (const auto& cashFlow : cashFlows) 
	{
		std::cout
			<< cashFlow->paymentDate().toString() // To use a function, "->" for pointer. "." for reference/object
			<< "     "
			<< cashFlow->amount()
			<< std::endl;

	}



}
