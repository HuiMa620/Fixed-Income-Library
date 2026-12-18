#pragma once
#include <vector>

namespace fixedincome
{
	class InterestRateSwap
	{
	public:
		InterestRateSwap(
			double notional,
			double fixedRate,
			const std::vector<double>& paymentTimes,
			const std::vector<double>& accrualFactors);

		InterestRateSwap(
			double notional,
			double fixedRate,
			double startTime,
			const std::vector<double>& paymentTimes,
			const std::vector<double>& accrualFactors);

		double notional() const;
		double fixedRate() const;
		double startTime() const;

		const std::vector<double>& paymentTimes() const;
		const std::vector<double>& accrualFactors() const;

		double maturity() const;

	private:
		double notional_;
		double fixedRate_;
		double startTime_;
		std::vector<double> paymentTimes_;
		std::vector<double> accrualFactors_;
	};
}