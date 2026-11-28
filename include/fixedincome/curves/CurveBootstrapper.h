#pragma once
#include "fixedincome/curves/InterpolatedDiscountCurve.h"
#include "fixedincome/market/DepositHelper.h"
#include "fixedincome/market/FRAHelper.h"
#include "fixedincome/market/SwapHelper.h"
#include "fixedincome/market/OISHelper.h"
#include "fixedincome/curves/DiscountCurve.h"

#include <vector>
#include <memory>

namespace fixedincome
{
	class CurveBootstrapper
	{
	public:
		static std::unique_ptr<DiscountCurve> bootstrap(
			const std::vector<DepositHelper>& deposits,
			const std::vector<FRAHelper>& fras,
			const std::vector<SwapHelper>& swaps);

		static std::unique_ptr<DiscountCurve> bootstrap(
			const std::vector<OISHelper>& oisHelpers);

	private:
		static double findDiscountFactor(
			double time,
			const std::vector<double>& times,
			const std::vector<double>& discountFactors);

		static void validateNewNodeTime(
			double newTime,
			const std::vector<double>& times);

		static double bootstrapSwapDiscountFactor(
			const SwapHelper& swap,
			const std::vector<double>& times,
			const std::vector<double>& discountFactors);

		static double bootstrapOISDiscountFactor(
			const OISHelper& ois,
			const std::vector<double>& times,
			const std::vector<double>& discountFactors);
	};
}