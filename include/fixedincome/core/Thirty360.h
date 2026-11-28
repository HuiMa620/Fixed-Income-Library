#pragma once

#include "fixedincome/core/DayCount.h"

namespace fixedincome
{
	class Thirty360 : public DayCount
	{
	public:
		double yearFraction(
			const Date& startDate, 
			const Date& endDate) const override;
	};
}