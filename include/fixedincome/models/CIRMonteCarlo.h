#pragma once
#include <cstddef>
#include <cstdint>
#include <random>

namespace fixedincome
{
	struct CIRMonteCarloResult
	{
		double price;
		double standardError;
		double ciLower;
		double ciUpper;
	};

	class CIRMonteCarlo
	{
	public:
		static double zeroCouponBondPrice(
			double r0,
			double kappa,
			double theta,
			double sigma,
			double T,
			std::size_t steps,
			std::size_t paths,
			std::uint64_t seed,
			std::size_t threadCount = 0);

		static CIRMonteCarloResult zeroCouponBondPriceWithStatistics(
				double r0,
				double kappa,
				double theta,
				double sigma,
				double T,
				std::size_t steps,
				std::size_t paths,
				std::uint64_t seed,
				std::size_t threadCount = 0);

	private:
		static double shortRatePath(
			double r0,
			double kappa,
			double theta,
			double sigma,
			double dt,
			double sqrtDt,
			std::size_t steps,
			std::mt19937_64& generator,
			std::normal_distribution<double>& normalDistribution);


		static void validateInputs(
			double r0,
			double kappa,
			double theta,
			double sigma,
			double T,
			std::size_t steps,
			std::size_t paths,
			std::uint64_t seed);
	};

}