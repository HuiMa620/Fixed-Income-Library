#pragma once
#include <vector>
#include "fixedincome/core/Date.h"
#include "fixedincome/core/Frequency.h"

#include "fixedincome/core/Calendar.h"
#include "fixedincome/core/BusinessDayConvention.h"
#include "fixedincome/core/DateGenerationRule.h"

namespace fixedincome
{
	class Schedule
	{
	public:
		Schedule(
			const Date& effectiveDate,
			const Date& maturityDate,
			Frequency frequency,
			const Calendar& calendar,
			BusinessDayConvention convention,
			bool endOfMonth,
			DateGenerationRule rule);

		const std::vector<Date>& unadjustedDates() const;
		const std::vector<Date>& adjustedDates() const;

	private:
		std::vector<Date> unadjustedDates_;
		std::vector<Date> adjustedDates_;
	};
}