#pragma once
#include <vector>

namespace fixedincome
{
	class OvernightIndexSwap
	{
	public:
		OvernightIndexSwap(
			double notional,
			double fixedRate,
			const std::vector<double>& paymentTimes,
			const std::vector<double>& accrualFactors);

		double notional() const;
		double fixedRate() const;

		const std::vector<double>& paymentTimes() const;
		const std::vector<double>& accrualFactors() const;

		double maturity() const;

	private:
		double notional_;
		double fixedRate_;
		std::vector<double> paymentTimes_;
		std::vector<double> accrualFactors_;
	};
}
	
