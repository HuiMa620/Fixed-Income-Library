#include "fixedincome/models/CIRMonteCarlo.h"
#include <vector>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <algorithm>
#include <thread>


namespace fixedincome
{
	double CIRMonteCarlo::zeroCouponBondPrice(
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
		auto result = zeroCouponBondPriceWithStatistics(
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


	CIRMonteCarloResult CIRMonteCarlo::zeroCouponBondPriceWithStatistics(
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
		validateInputs(
			r0,
			kappa,
			theta,
			sigma,
			T,
			steps,
			paths,
			seed);

		if (T == 0.0)
		{
			return CIRMonteCarloResult{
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
		double sqrtDt = std::sqrt(dt);

		// single thread count computing
		if (threadCount == 1)
		{
			std::mt19937_64 generator(seed);
			std::normal_distribution<double> normalDistribution(0.0, 1.0);

			double totalSum = 0.0;
			double totalSquaredSum = 0.0;
			for (std::size_t i = 0; i < paths; ++i)
			{
				double discountFactor = shortRatePath(
					r0,
					kappa,
					theta,
					sigma,
					dt,
					sqrtDt,
					steps,
					generator,
					normalDistribution);

				totalSum += discountFactor;
				totalSquaredSum += discountFactor * discountFactor;
			}

			double mean = totalSum / static_cast<double>(paths);
			double variance = (totalSquaredSum - static_cast<double>(paths) * mean * mean) / (static_cast<double>(paths) - 1);
			double standardError = std::sqrt(std::max(0.0, variance / static_cast<double>(paths)));
			double ciLower = mean - 1.96 * standardError;
			double ciUpper = mean + 1.96 * standardError;

			return CIRMonteCarloResult{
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
						double discountFactor = CIRMonteCarlo::shortRatePath(
							r0,
							kappa,
							theta,
							sigma,
							dt,
							sqrtDt,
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

		return CIRMonteCarloResult{
				mean,
				standardError,
				ciLower,
				ciUpper };

	}


	double CIRMonteCarlo::shortRatePath(
		double r0,
		double kappa,
		double theta,
		double sigma,
		double dt,
		double sqrtDt,
		std::size_t steps,
		std::mt19937_64& generator,
		std::normal_distribution<double>& normalDistribution)
	{
		double r = r0;
		double integral = 0.0;
		for (std::size_t i = 0; i < steps; ++i)
		{
			double Z = normalDistribution(generator);
			double rPositive = std::max(r, 0.0);
			double rNext = r + kappa * (theta - rPositive) * dt + sigma * std::sqrt(rPositive) * sqrtDt * Z;
			double rNextPositive = std::max(rNext, 0.0);
			integral += 0.5 * (rPositive + rNextPositive) * dt;
			r = rNext;
		}

		return std::exp(-integral);

	}


	void CIRMonteCarlo::validateInputs(
		double r0,
		double kappa,
		double theta,
		double sigma,
		double T,
		std::size_t steps,
		std::size_t paths,
		std::uint64_t seed)
	{
		if (!std::isfinite(r0) || r0 < 0.0)
		{
			throw std::invalid_argument(
				"r0 must be finite and nonnegative.");
		}

		if (!std::isfinite(kappa) || kappa <= 0.0)
		{
			throw std::invalid_argument(
				"kappa must be finite and positive.");
		}

		if (!std::isfinite(theta) || theta <= 0.0)
		{
			throw std::invalid_argument(
				"theta must be finite and positive.");
		}

		if (!std::isfinite(sigma) || sigma < 0.0)
		{
			throw std::invalid_argument(
				"sigma must be finite and nonnegative.");
		}

		if (!std::isfinite(T) || T < 0.0)
		{
			throw std::invalid_argument(
				"T must be finite and nonnegative.");
		}

		if (steps == 0)
		{
			throw std::invalid_argument(
				"step number must be positive.");
		}

		if (paths < 2)
		{
			throw std::invalid_argument(
				"path number cannot be smaller than 2.");
		}

		if (!std::isfinite(seed))
		{
			throw std::invalid_argument(
				"seed must be finite.");
		}
	}

}