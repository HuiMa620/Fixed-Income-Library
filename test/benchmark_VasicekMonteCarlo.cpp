#include "fixedincome/models/VasicekMonteCarlo.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <vector>
#include <thread>
#include <cstddef>
#include <cstdint>

int main()
{
	using namespace fixedincome;
	using Clock = std::chrono::steady_clock;

	const double r0 = 0.05;
	const double kappa = 0.6;
	const double theta = 0.04;
	const double sigma = 0.015;
	const double T = 1.0;

	const std::size_t steps = 1000;
	const std::size_t paths = 100'000;
	const std::uint64_t seed = 42;

	const std::vector<std::size_t> threadCounts = { 1, 2, 4, 8, 16 };

	std::cout
		<< "Hardware concurrency: "
		<< std::thread::hardware_concurrency()
		<< "\n\n";

	std::cout
		<< std::fixed
		<< std::setprecision(6);

	double singleThreadTime = 0.0;

	for (std::size_t threads : threadCounts)
	{
		auto start = Clock::now();

		double price = VasicekMonteCarlo::zeroCouponBondPrice(
			r0,
			kappa,
			theta,
			sigma,
			T,
			steps,
			paths,
			seed,
			threads);			

		auto end = Clock::now();

		double elapsed = std::chrono::duration<double>(end - start).count();

		if (threads == 1)
		{
			singleThreadTime = elapsed;
		}

		double speedup = singleThreadTime / elapsed;

		std::cout
			<< "Threads: " << std::setw(2) << threads
			<< " | Time: " << std::setw(10) << elapsed
			<< " s | Speedup: " << std::setw(7) << speedup
			<< "x | Price: " << price
			<< "\n";
	}


	double singleRunTime = 0.0;
	int threads = 16;
	for (int i = 1; i < 11; ++i)
	{
		auto start = Clock::now();
		int pathsPerRun = 10'000 * i;
		double price = VasicekMonteCarlo::zeroCouponBondPrice(
			r0,
			kappa,
			theta,
			sigma,
			T,
			steps,
			pathsPerRun,
			seed,
			threads);

		auto end = Clock::now();

		double elapsed = std::chrono::duration<double>(end - start).count();

		std::cout
			<< "Threads: " << std::setw(2) << threads
			<< " | Time: " << std::setw(10) << elapsed
			<< "s | Price: " << price
			<< "\n";
	}

	return 0;
}