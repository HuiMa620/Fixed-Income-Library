#pragma once
#include "fixedincome/core/Calendar.h"

namespace fixedincome
{
	class WeekendOnlyCalendar : public Calendar
	{
	public:
		bool isBusinessDay(
			const Date& date) const override;
	};
}