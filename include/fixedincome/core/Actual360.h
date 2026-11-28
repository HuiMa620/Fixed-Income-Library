#pragma once

#include "fixedincome/core/DayCount.h"

namespace fixedincome
{
	class Actual360 : public DayCount
	{
	public:
		double yearFraction(
			const Date& startDate,
			const Date& endDate) const override;
	};
}