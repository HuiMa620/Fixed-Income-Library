#pragma once
#include <vector>

namespace fixedincome
{
	class SwapHelper
	{
	public:
		SwapHelper(
			double maturity,
			double swapRate,
			const std::vector<double>& paymentTimes,
			const std::vector<double>& accrualFactors);

		double maturity() const;
		double swapRate() const;
		const std::vector<double>& paymentTimes() const;
		const std::vector<double>& accrualFactors() const;

		double impliedDiscountFactor(
			const std::vector<double>& previousDiscountFactors) const;

	private:
		double maturity_;
		double swapRate_;
		std::vector<double> paymentTimes_;
		std::vector<double> accrualFactors_;
	};
}