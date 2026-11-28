#pragma once

#include "fixedincome/core/BusinessDayConvention.h"
#include "fixedincome/core/Date.h"

namespace fixedincome
{
	class Calendar
	{
	public:
		virtual ~Calendar() = default;

		virtual bool isBusinessDay(
			const Date& date) const = 0;

		bool isHoliday(
			const Date& date) const;

		Date adjust(
			const Date& date,
			BusinessDayConvention convention) const;

		Date advanceBusinessDays(
			const Date& date,
			int businessDays) const;
	};
}