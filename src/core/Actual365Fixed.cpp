#include "fixedincome/core/Actual365Fixed.h"

namespace fixedincome
{
	double Actual365::yearFraction(
		const Date& startDate,
		const Date& endDate) const
	{
		int actualDays = endDate - startDate;

		return static_cast<double>(actualDays) / 365.0;
	}
}