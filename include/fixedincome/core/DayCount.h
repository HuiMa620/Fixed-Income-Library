#pragma once
#include "fixedincome/core/Date.h"

namespace fixedincome
{
	class DayCount
	{
	public:
		virtual ~DayCount() = default;

		virtual double yearFraction(
			const Date& startDate,
			const Date& endDate) const = 0;
	};
}