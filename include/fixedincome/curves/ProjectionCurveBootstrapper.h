#pragma once
#include "fixedincome/curves/DiscountCurve.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include <vector>
#include <memory>

namespace fixedincome
{
	class ProjectionCurveBootstrapper
	{
	public:
		static std::unique_ptr<DiscountCurve> bootstrap(
			const DiscountCurve& discountCurve,
			const std::vector<DepositHelper>& deposits,
			const std::vector<FRAHelper>& fras,
			const std::vector<SwapHelper>& swaps);

	private:
		static double findProjectionFactor(
			double time,
			const DiscountCurve& discountCurve,
			const std::vector<double>& times,
			const std::vector<double>& projectionFactors);

		static double bootstrapSwapProjectionFactor(
			const SwapHelper& swap,
			const DiscountCurve& discountCurve,
			const std::vector<double>& times,
			const std::vector<double>& projectionFactors);

		static void validateNewNodeTime(
			double newTime,
			const std::vector<double>& times);
	};
}