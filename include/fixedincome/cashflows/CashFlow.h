#pragma once

#include "fixedincome/core/Date.h"

namespace fixedincome
{
	class CashFlow
	{
	public:
		virtual ~CashFlow() = default;

		virtual Date paymentDate() const = 0;
		virtual double amount() const = 0;
	};
}