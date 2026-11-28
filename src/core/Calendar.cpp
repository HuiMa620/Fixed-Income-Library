#include "fixedincome/core/Calendar.h"

#include <stdexcept>

namespace fixedincome
{
	bool Calendar::isHoliday(const Date& date) const
	{
		return !isBusinessDay(date);
	}

	Date Calendar::adjust(const Date& date, BusinessDayConvention convention) const
	{
		if (convention == BusinessDayConvention::Unadjusted)
		{
			return date;
		}

		if (isBusinessDay(date))
		{
			return date;
		}

		if (convention == BusinessDayConvention::Following)
		{
			Date adjustedDate = date;

			while (!isBusinessDay(adjustedDate))
			{
				adjustedDate = adjustedDate + 1;
			}

			return adjustedDate;
		}

		if (convention == BusinessDayConvention::Preceding)
		{
			Date adjustedDate = date;

			while (!isBusinessDay(adjustedDate))
			{
				adjustedDate = adjustedDate - 1;
			}
			return adjustedDate;
		}

		if (convention == BusinessDayConvention::ModifiedFollowing)
		{
			Date followingDate =
				adjust(date, BusinessDayConvention::Following);

			if (followingDate.month() == date.month())
			{
				return followingDate;
			}
			return adjust(date, BusinessDayConvention::Preceding);
		}

		if (convention == BusinessDayConvention::ModifiedPreceding)
		{
			Date precedingDate = adjust(date, BusinessDayConvention::Preceding);

			if (precedingDate.month() == date.month())
			{
				return precedingDate;
			}

			return adjust(date, BusinessDayConvention::Following);
		}

		throw std::invalid_argument("Unsupported business day convention.");
	}

	Date Calendar::advanceBusinessDays(
		const Date& date,
		int businessDays) const
	{
		if (businessDays == 0)
		{
			return date;
		}
		else if (businessDays > 0)
		{
			int count = 0;
			Date  currentDate = date;

			while (count != businessDays)
			{
				currentDate = currentDate + 1;
				if (isBusinessDay(currentDate))
				{
					count++;
				}
			}
			return currentDate;
		}
		else if (businessDays < 0)
		{
			int count = 0;
			Date currentDate = date;

			while (count != businessDays)
			{
				currentDate = currentDate - 1;
				if (isBusinessDay(currentDate))
				{
					count--;
				}
			}
			return currentDate;
		}

		throw std::invalid_argument("Unsupported business day number.");
	}
}