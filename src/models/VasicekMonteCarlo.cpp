#include "fixedincome/models/VasicekMonteCarlo.h"
#include <random>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <thread>
#include <algorithm>

namespace fixedincome
{
	double VasicekMonteCarlo::zeroCouponBondPrice(
		double r0,
		double kappa,
		double theta,
		double sigma,
		double T,
		std::size_t steps,
		std::size_t paths,
		std::uint64_t seed,
		std::size_t threadCount)
	{
		auto result = VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
			r0,
			kappa,
			theta,
			sigma,
			T,
			steps,
			paths,
			seed,
			threadCount);

		return result.price;
	}


	MonteCarloResult VasicekMonteCarlo::zeroCouponBondPriceWithStatistics(
		double r0,
		double kappa,
		double theta,
		double sigma,
		double T,
		std::size_t steps,
		std::size_t paths,
		std::uint64_t seed,
		std::size_t threadCount)
	{
		if (!std::isfinite(r0))
		{
			throw std::invalid_argument(
				"r0 must be finite.");
		}

		if (kappa <= 0.0 || !std::isfinite(kappa))
		{
			throw std::invalid_argument(
				"kappa must be positive and finite.");
		}

		if (!std::isfinite(theta))
		{
			throw std::invalid_argument(
				"theta must be finite.");
		}

		if (sigma < 0.0 || !std::isfinite(sigma))
		{
			throw std::invalid_argument(
				"sigma must be non-negative and finite.");
		}

		if (!std::isfinite(T) || T < 0.0)
		{
			throw std::invalid_argument(
				"T must be finite and non-negative.");
		}

		if (steps == 0)
		{
			throw std::invalid_argument(
				"steps must be positive.");
		}

		if (paths < 2)
		{
			throw std::invalid_argument(
				"At least two paths are required for statistics.");
		}

		if (!std::isfinite(seed))
		{
			throw std::invalid_argument(
				"seed must be finite.");
		}

		if (T == 0.0)
		{
			return MonteCarloResult{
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

		double dt = T / steps;
		double r = r0;
		double decay = std::exp(-kappa * dt);
		double stddev = sigma * std::sqrt(
			-std::expm1(-2.0 * kappa * dt) / (2.0 * kappa));

		// Do not create more threads than paths
		threadCount = std::min(threadCount, paths);

		if (threadCount == 1)
		{
			std::mt19937_64 generator(seed);
			std::normal_distribution<double> normalDistribution(0.0, 1.0);

			double totalSum = 0.0;
			double totalSquaredSum = 0.0;

			double discountFactor = 0.0;
			for (std::size_t i = 0; i < paths; ++i)
			{
				discountFactor = VasicekMonteCarlo::shortRatePath(
					r0,
					theta,
					dt,
					decay,
					stddev,
					steps,
					generator,
					normalDistribution);

				totalSum += discountFactor;
				totalSquaredSum += discountFactor * discountFactor;
			}

			double mean = totalSum / static_cast<double>(paths);
			double variance = (totalSquaredSum - paths * mean * mean) / (paths - 1);
			double standardError = std::sqrt(std::max(0.0, variance / paths));
			double ciLower = mean - 1.96 * standardError;
			double ciUpper = mean + 1.96 * standardError;

			return MonteCarloResult{
				mean,
				standardError,
				ciLower,
				ciUpper };
		}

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
						double discountFactor = VasicekMonteCarlo::shortRatePath(
							r0,
							theta,
							dt,
							decay,
							stddev,
							steps,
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

		return MonteCarloResult{
				mean,
				standardError,
				ciLower,
				ciUpper };
	}



	double VasicekMonteCarlo::shortRatePath(
		double r0,
		double theta,
		double dt,
		double decay,
		double stddev,
		std::size_t steps,
		std::mt19937_64& generator,
		std::normal_distribution<double>& normalDistribution)
	{
		// a single path
		double r = r0;
		double integral = 0.0;
		for (std::size_t i = 0; i < steps; ++i)
		{
			double Z = normalDistribution(generator);
			double rNext = theta + (r - theta) * decay + stddev * Z;
			integral += 0.5 * (r + rNext) * dt;
			r = rNext;
		}

		double discountFactor = std::exp(-integral);
		return discountFactor;
	}

}