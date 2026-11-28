#include "fixedincome/core/WeekendOnlyCalendar.h"

namespace fixedincome
{
	bool WeekendOnlyCalendar::isBusinessDay(
		const Date& date) const
	{
		Weekday weekday = date.weekday();

		return weekday != Weekday::Saturday
			&& weekday != Weekday::Sunday;
	}
}