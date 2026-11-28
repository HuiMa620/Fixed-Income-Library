#include "fixedincome/core/ActualActualISDA.h"


namespace fixedincome
{
	double ActualActualISDA::yearFraction(
		const Date& startDate,
		const Date& endDate) const
	{
		Date currentDate = startDate;
		double yearFraction = 0;
		int currentYear = 0;
		//Date nextYearStart = startDate;
		Date periodEnd = startDate;
		int actualDays = 0;
		double denominator = 0;

		while (currentDate < endDate)
		{
			currentYear = currentDate.year();
			Date nextYearStart(currentYear + 1, 1, 1);

			if (nextYearStart < endDate)
			{
				periodEnd = nextYearStart;
			}
			else
			{
				periodEnd = endDate;
			}

			actualDays = periodEnd - currentDate;

			if (currentDate.isLeapYear())
			{
				denominator = 366.0;
			}
			else
			{
				denominator = 365.0;
			}

			yearFraction += static_cast<double>(actualDays) / denominator;

			currentDate = periodEnd;
		}

		return yearFraction;
	}
}