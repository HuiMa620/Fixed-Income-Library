#include "fixedincome/models/HullWhiteModel.h"
#include "fixedincome/models/HullWhiteMonteCarlo.h"
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <thread>
#include <algorithm>


namespace fixedincome
{
	HullWhiteMonteCarloResult HullWhiteMonteCarlo::zeroCouponBondPriceWithStatistics(
		const HullWhiteModel& model,
		double T,
		std::size_t steps,
		std::size_t paths,
		std::uint64_t seed,
		std::size_t threadCount)
	{
		if (!std::isfinite(T) || T < 0.0)
		{
			throw std::invalid_argument(
				"T must be nonnegative and finite");
		}

		if (paths <= 1)
		{
			throw std::invalid_argument(
				"At least two paths are required for statistics.");
		}

		if (steps == 0)
		{
			throw std::invalid_argument(
				"steps cannot be 0.");
		}

		if (T == 0.0)
		{
			return HullWhiteMonteCarloResult{
				1.0,
				0.0,
				1.0,
				1.0 };
		}

		if (threadCount == 0)
		{
			threadCount = std::thread::hardware_concurrency();
		}

		if (threadCount == 0)
		{
			threadCount = 1;
		}

		threadCount = std::min(threadCount, paths);

		double dt = T / steps;

		std::vector<double> phi;
		for (std::size_t i = 0; i <= steps; ++i)
		{
			double value = model.phi(dt * i);
			phi.push_back(value);
		}

		if (threadCount == 1)
		{
			std::mt19937_64 generator(seed);
			std::normal_distribution<double> normalDistribution(0.0, 1.0);

			double totalSum = 0.0;
			double totalSquaredSum = 0.0;
			double discountFactor = 0.0;

			for (std::size_t i = 0; i < paths; ++i)
			{
				discountFactor = HullWhiteMonteCarlo::shortRatePath(
					model,
					dt,
					steps,
					phi,
					generator,
					normalDistribution);

				totalSum += discountFactor;
				totalSquaredSum += discountFactor * discountFactor;
			}

			double mean = totalSum / static_cast<double>(paths);
			double variance = (totalSquaredSum - paths * mean * mean) / (static_cast<double>(paths) - 1);
			double standardError = std::sqrt(std::max(0.0, variance / static_cast<double>(paths)));
			double ciLower = mean - 1.96 * standardError;
			double ciUpper = mean + 1.96 * standardError;

			return HullWhiteMonteCarloResult{
				mean,
				standardError,
				ciLower,
				ciUpper };
		}

		// parallel computing
		std::vector<double> partialSums(threadCount, 0.0);
		std::vector<double> partialSquaredSums(threadCount, 0.0);

		std::vector<std::thread> workers;

		workers.reserve(threadCount);

		for (std::size_t j = 0; j < threadCount; ++j)
		{
			workers.emplace_back([&, j]()
				{
					// Each thread owns its RNG
					std::mt19937_64 generator(seed + j);
					std::normal_distribution<double> normalDistribution(0.0, 1.0);

					// Distribute paths across threads
					std::size_t localPaths = paths / threadCount + (j < paths % threadCount ? 1 : 0);

					double localSum = 0.0;
					double localSquaredSum = 0.0;

					for (std::size_t i = 0; i < localPaths; ++i)
					{
						double discountFactor = HullWhiteMonteCarlo::shortRatePath(
							model,
							dt,
							steps,
							phi,
							generator,
							normalDistribution);

						localSum += discountFactor;
						localSquaredSum += discountFactor * discountFactor;
					}
					partialSums[j] = localSum;
					partialSquaredSums[j] = localSquaredSum;
				});
		}

		// Wait for all threads to finish
		for (auto& worker : workers)
		{
			worker.join();
		}

		// Combine partial sums
		double totalSum = 0.0;
		double totalSquaredSum = 0.0;

		for (std::size_t j = 0; j < threadCount; ++j)
		{
			totalSum += partialSums[j];
			totalSquaredSum += partialSquaredSums[j];
		}

		double mean = totalSum / static_cast<double>(paths);
		double variance = (totalSquaredSum - paths * mean * mean) / (paths - 1);
		double standardError = std::sqrt(std::max(0.0, variance / paths));
		double ciLower = mean - 1.96 * standardError;
		double ciUpper = mean + 1.96 * standardError;

		return HullWhiteMonteCarloResult{
				mean,
				standardError,
				ciLower,
				ciUpper };
	}


	double HullWhiteMonteCarlo::zeroCouponBondPrice(
		const HullWhiteModel& model,
		double T,
		std::size_t steps,
		std::size_t paths,
		std::uint64_t seed,
		std::size_t threadCount)
	{
		auto result = HullWhiteMonteCarlo::zeroCouponBondPriceWithStatistics(
			model,
			T,
			steps,
			paths,
			seed,
			threadCount);

		return result.price;
	}



	double HullWhiteMonteCarlo::shortRatePath(
		const HullWhiteModel& model,
		double dt,
		std::size_t steps,
		const std::vector<double>& phi,
		std::mt19937_64& generator,
		std::normal_distribution<double>& normalDistribution)
	{
		double a = model.meanReversion();
		double sigma = model.volatility();

		if (a <= 0.0 || !std::isfinite(a))
		{
			throw std::invalid_argument(
				"Mean reversion speed a must be positive and finite.");
		}

		if (sigma < 0.0 || !std::isfinite(sigma))
		{
			throw std::invalid_argument(
				"Short-rate volatility must be nonnegative and finite.");
		}

		if (dt <= 0.0 || !std::isfinite(dt))
		{
			throw std::invalid_argument(
				"dt must be positive and finite");
		}

		double expFactor = std::exp(-a * dt);
		double varianceFactor = -std::expm1(- 2.0 * a * dt) / (2.0 * a);
		double stdFactor = sigma * std::sqrt(varianceFactor);
		
		double x = 0.0;
		double integral = 0.0;

		for (std::size_t i = 0; i < steps; ++i)
		{
			double r0 = x + phi[i]; 
			double Z = normalDistribution(generator);
			double xNext = x * expFactor + stdFactor * Z;
			double r1 = xNext + phi[i + 1];
			integral += 0.5 * (r0 + r1) * dt;

			x = xNext;
		}

		return std::exp(-integral);
	}
}