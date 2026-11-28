#include <iostream>
#include <stdexcept>

#include "fixedincome/core/Date.h"

int main()
{
	fixedincome::Date d1(2026, 11, 3);
	fixedincome::Date d2(2026, 12, 3);

	std::cout
		<< "d1 = "
		<< d1.toString()
		<< std::endl;

	std::cout
		<< "weekday = "
		<< fixedincome::weekdayToString(d1.weekday())
		<< std::endl;

	std::cout
		<< "is leap year = "
		<< d1.isLeapYear()
		<< std::endl;

	std::cout
		<< "2024-02-29 is leap year = "
		<< fixedincome::Date(2024, 2, 29).isLeapYear()
		<< std::endl;

	std::cout
		<< "2026-11-30 is end of month = "
		<< fixedincome::Date(2026, 11, 30).isEndOfMonth()
		<< std::endl;

	std::cout
		<< "2026-11-29 is end if month = "
		<< fixedincome::Date(2026, 11, 29).isEndOfMonth()
		<< std::endl;

	std::cout
		<< "d1 < d2 = "
		<< (d1 < d2)
		<< std::endl;

	std::cout
		<< "d1 + 30 = "
		<< (d1 + 30).toString()
		<< std::endl;

	std::cout
		<< "d2 - d1 = "
		<< (d2 - d1)
		<< " days"
		<< std::endl;

	try
	{
		fixedincome::Date invalidDate(2026, 2, 30);
	}
	catch (const std::invalid_argument& e)
	{
		std::cout
			<< "Caught expected exception: "
			<< e.what()
			<< std::endl;
	}


	fixedincome::Date am_d1(2026, 1, 15);
	std::cout
		<< am_d1.toString()
		<< " + 6M = "
		<< am_d1.addMonths(6).toString()
		<< std::endl;

	fixedincome::Date am_d2(2026, 1, 31);
	std::cout
		<< am_d2.toString()
		<< " + 1M = "
		<< am_d2.addMonths(1).toString()
		<< std::endl;

	fixedincome::Date am_d3(2028, 1, 31);
	std::cout
		<< am_d3.toString()
		<< " + 1M = "
		<< am_d3.addMonths(1).toString()
		<< std::endl;

	fixedincome::Date am_d4(2026, 3, 31);
	std::cout
		<< am_d4.toString()
		<< " - 1M = "
		<< am_d4.addMonths(-1).toString()
		<< std::endl;

	return 0;
}