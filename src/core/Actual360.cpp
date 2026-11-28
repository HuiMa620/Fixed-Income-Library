#include "fixedincome/core/Actual360.h"

namespace fixedincome
{
	double Actual360::yearFraction(
		const Date& startDate,
		const Date& endDate) const
	{
		int actualDays = endDate - startDate;

		return static_cast<double>(actualDays) / 360.0;
	}
}