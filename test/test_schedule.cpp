#include <iostream>
#include "fixedincome/core/Date.h"
#include "fixedincome/core/Frequency.h"
#include "fixedincome/core/Schedule.h"
#include "fixedincome/core/WeekendOnlyCalendar.h"
#include "fixedincome/core/BusinessDayConvention.h"
#include "fixedincome/core/DateGenerationRule.h"

int main()
{
	using namespace fixedincome;

	Date effectiveDate(2026, 1, 31);
	Date maturityDate(2026, 5, 31);
	WeekendOnlyCalendar calendar;

	Schedule schedule(
		effectiveDate,
		maturityDate,
		Frequency::Monthly,
		calendar,
		BusinessDayConvention::ModifiedFollowing,
		true,
		DateGenerationRule::Forward);

	std::cout
		<< "Unadjusted monthly schedule: "
		<< std::endl;

	for (const Date& date : schedule.unadjustedDates())
	{
		std::cout
			<< date.toString()
			<< std::endl;
	}

	std::cout
		<< "Adjusted monthly schedule: "
		<< std::endl;

	for (const Date& date : schedule.adjustedDates())
	{
		std::cout
			<< date.toString()
			<< std::endl;
	}

	Date effectiveDateR(2026, 1, 15);
	Date maturityDateR(2027, 3, 15);

	Schedule forwardSchedule(
		effectiveDateR,
		maturityDateR,
		Frequency::SemiAnnual,
		calendar,
		BusinessDayConvention::Unadjusted,
		false,
		DateGenerationRule::Forward);

	std::cout
		<< "Forward Unadjusted semiannual schedule: "
		<< std::endl;

	for (const Date& date : forwardSchedule.unadjustedDates())
	{
		std::cout
			<< date.toString()
			<< std::endl;
	}


	Schedule backwardSchedule(
		effectiveDateR,
		maturityDateR,
		Frequency::SemiAnnual,
		calendar,
		BusinessDayConvention::Unadjusted,
		false,
		DateGenerationRule::Backward);

	std::cout
		<< "Backward Unadjusted semiannual schedule: "
		<< std::endl;

	for (const Date& date : backwardSchedule.unadjustedDates())
	{
		std::cout
			<< date.toString()
			<< std::endl;
	}

	return 0;
}