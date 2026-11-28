#include "fixedincome/core/Schedule.h"
#include <stdexcept>
#include <algorithm>

namespace fixedincome
{
	Schedule::Schedule(
		const Date& effectiveDate,
		const Date& maturityDate,
		Frequency frequency,
		const Calendar& calendar,
		BusinessDayConvention convention,
		bool endOfMonth,
		DateGenerationRule rule)
	{
		if (maturityDate <= effectiveDate)
		{
			throw std::invalid_argument("Maturity date must be after effective date.");
		}

		int frequencyValue = static_cast<int>(frequency);
		int monthsPerPeriod = 12 / frequencyValue;
		int periodNumber = 1;

		if (rule == DateGenerationRule::Forward)
		{
			unadjustedDates_.push_back(effectiveDate);
			while (true)
			{
				Date nextDate =
					effectiveDate.addMonths(periodNumber * monthsPerPeriod);

				if (endOfMonth && effectiveDate.isEndOfMonth())
				{
					nextDate = nextDate.endOfMonth();
				}

				if (nextDate >= maturityDate)
				{
					break;
				}
				unadjustedDates_.push_back(nextDate);
				periodNumber += 1;
			}

			unadjustedDates_.push_back(maturityDate);
		}
		else if (rule == DateGenerationRule::Backward)
		{
			unadjustedDates_.push_back(maturityDate);
			while (true)
			{
				Date nextDate = maturityDate.addMonths(0 - periodNumber * monthsPerPeriod);

				if (endOfMonth && maturityDate.isEndOfMonth())
				{
					nextDate = nextDate.endOfMonth();
				}

				if (nextDate <= effectiveDate)
				{
					break;
				}
				unadjustedDates_.push_back(nextDate);
				periodNumber += 1;
			}

			unadjustedDates_.push_back(effectiveDate);
			std::reverse(unadjustedDates_.begin(), unadjustedDates_.end());
		}
		else
		{
			throw std::invalid_argument("Unsupported date generation rule.");
		}
		

		for (const Date& date : unadjustedDates_)
		{
			Date adjustedDate = calendar.adjust(date, convention);
			adjustedDates_.push_back(adjustedDate);
		}
	}

	const std::vector<Date>& Schedule::unadjustedDates() const
	{
		return unadjustedDates_;
	}

	const std::vector<Date>& Schedule::adjustedDates() const
	{
		return adjustedDates_;
	}
}