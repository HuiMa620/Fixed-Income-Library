#pragma once
#include "fixedincome/models/HullWhiteModel.h"
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

namespace fixedincome
{
	struct HullWhiteMonteCarloResult
	{
		double price;
		double standardError;
		double ciLower;
		double ciUpper;
	};

	class HullWhiteMonteCarlo
	{
	public:
		static HullWhiteMonteCarloResult zeroCouponBondPriceWithStatistics(
			const HullWhiteModel& model,
			double T,
			std::size_t steps,
			std::size_t paths,
			std::uint64_t seed,
			std::size_t threadCount = 0);

		static double zeroCouponBondPrice(
			const HullWhiteModel& model,
			double T,
			std::size_t steps,
			std::size_t paths,
			std::uint64_t seed,
			std::size_t threadCount = 0);

	private:
		static double shortRatePath(
			const HullWhiteModel& model,
			double dt,
			std::size_t steps,
			const std::vector<double>& phi,
			std::mt19937_64& generator,
			std::normal_distribution<double>& normalDistribution);
	};

}