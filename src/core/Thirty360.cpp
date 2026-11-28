#include "fixedincome/core/Thirty360.h"

namespace fixedincome
{
	double Thirty360::yearFraction(
		const Date& startDate,
		const Date& endDate) const
	{
		int years = endDate.year() - startDate.year();
		int months = endDate.month() - startDate.month();
		int startday = startDate.day();
		int endday = endDate.day();

		int days;
		int totalDays;

		if (endDate.month() == 2 && startDate.month() == 2 &&
			endDate.isEndOfMonth() && startDate.isEndOfMonth())
		{
			endday = 30;
		}

		if (startDate.month() == 2 && startDate.isEndOfMonth())
		{
			startday = 30;
		}

		if (startday == 31)
		{
			startday = 30;
		}

		if (endday == 31 && startday >= 30)
		{
			endday = 30;
		}
		days = endday - startday;
		totalDays = 360 * years + 30 * months + days;
		return static_cast<double>(totalDays) / 360.0;
	}
}