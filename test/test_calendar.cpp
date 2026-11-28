#include <iostream>
#include "fixedincome/core/Date.h"
#include "fixedincome/core/WeekendOnlyCalendar.h"
#include "fixedincome/core/BusinessDayConvention.h"

int main()
{
	using namespace fixedincome;

	WeekendOnlyCalendar calendar;
	
	Date saturday(2026, 11, 7);

	std::cout
		<< "Original: "
		<< saturday.toString()
		<< std::endl;

	std::cout
		<< "Following: "
		<< calendar.adjust(
			saturday,
			BusinessDayConvention::Following).toString()
		<< std::endl;

	std::cout
		<< "Preceding: "
		<< calendar.adjust(
			saturday,
			BusinessDayConvention::Preceding).toString()
		<< std::endl;

	Date monthEnd(2026, 1, 31);

	std::cout
		<< "Month-end original: "
		<< monthEnd.toString()
		<< std::endl;

	std::cout
		<< "Following: "
		<< calendar.adjust(
			monthEnd,
			BusinessDayConvention::Following).toString()
		<< std::endl;

	std::cout
		<< "Modified Following: "
		<< calendar.adjust(
			monthEnd,
			BusinessDayConvention::ModifiedFollowing).toString()
		<< std::endl;

	Date friday(2026, 11, 6);

	Date plusTwo = calendar.advanceBusinessDays(friday, 2);

	std::cout
		<< friday.toString()
		<< " + 2 business days = "
		<< plusTwo.toString()
		<< std::endl;

	Date tuesday(2026, 11, 10);

	Date minusTwo =
		calendar.advanceBusinessDays(tuesday, -2);

	std::cout
		<< tuesday.toString()
		<< " - 2 business days = "
		<< minusTwo.toString()
		<< std::endl;

	Date zero = calendar.advanceBusinessDays(friday, 0);

	std::cout
		<< friday.toString()
		<< " + 0 business days = "
		<< zero.toString()
		<< std::endl;


	return 0;	
}