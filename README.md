# Fixed Income Pricing & Risk Library

**A C++20 library for fixed-income valuation, yield-curve construction, interest-rate derivatives, risk sensitivities, and short-rate models.**

This project is a self-directed implementation of core fixed-income quantitative finance methods. It connects market conventions and cash-flow mechanics to curve bootstrapping, multi-curve pricing, volatility models, and stochastic interest-rate dynamics. The emphasis is on **transparent mathematical implementations, modular C++ design, and numerical validation** rather than a trading interface or production market-data integration.

**Current status:** Research/portfolio implementation (v0.1.0). The core modules listed below are implemented; further model extensions and validation are planned.

## Highlights

- **Curve construction:** discount and zero curves, linear/log-linear interpolation, instrument-based bootstrapping, and separate discounting/projection curves.
- **Cash products:** fixed-rate bonds, FRAs, interest-rate swaps (IRS), and overnight index swaps (OIS).
- **Derivatives:** caplets/floorlets, caps/floors, European swaptions, and European options on zero-coupon bonds.
- **Pricing models:** Black–76, Bachelier (normal), and Vasicek, CIR, and one-factor Hull–White short-rate models.
- **Risk:** bond yield sensitivities, parallel curve shifts, and quote-bumped bucketed DV01 with curve rebuilding.
- **Numerics:** root finding, implied-volatility inversion, expiry/strike volatility-surface interpolation, and multithreaded Monte Carlo with sampling-error estimates.
- **Validation:** standalone C++ tests for pricing identities, analytical benchmarks, model edge cases, and Monte Carlo behavior.

## Implemented Components

| Area | Implementations |
| --- | --- |
| Dates & conventions | Date, calendars, business-day adjustment, schedule generation; Actual/360, Actual/365 Fixed, Actual/Actual ISDA, 30/360 |
| Cash flows & bonds | Fixed coupons, redemptions, fixed-rate bonds; clean/dirty price, accrued interest, yield to maturity, duration, convexity |
| Curves | DiscountCurve abstraction, interpolated discount curves, zero curves, log-linear discount curves, parallel-shifted curves |
| Bootstrapping | Deposit, FRA, swap, and OIS market helpers; discount-curve and projection-curve bootstrapping |
| Linear rate products | FRA, IRS, OIS pricing; multi-curve IRS valuation |
| Options | Black–76, Bachelier, caplet/floorlet, cap/floor, European swaption, Hull–White zero-coupon bond option |
| Volatility | Implied-volatility solver; expiry/strike grid with bilinear volatility or total-variance interpolation |
| Short-rate models | Vasicek, CIR, Hull–White 1F; analytical zero-coupon bond pricing and Monte Carlo implementations |
| Risk | Parallel curve sensitivity and bucketed quote DV01 |
| Numerical utilities | Linear interpolation and bisection-based root solving |

### Multi-curve pricing

The library separates **discounting** from **forward-rate projection** where appropriate. For a fixed-for-floating swap, the floating leg uses projected forward rates while both legs are discounted with the discount curve:

\[
PV_{\mathrm{float}}=N\sum_i \alpha_i F_i^{\mathrm{proj}}P^{\mathrm{disc}}(0,T_i),
\qquad
PV_{\mathrm{fixed}}=NK\sum_i\alpha_iP^{\mathrm{disc}}(0,T_i).
\]

The project includes curve-building helpers and a projection-curve bootstrapper for this framework. This is a simplified implementation, not a complete market convention or collateral framework.

### Short-rate models and Monte Carlo

The model layer includes:

- **Vasicek:** Gaussian mean-reverting short rates, analytical moments and zero-coupon bond pricing, Monte Carlo simulation.
- **CIR:** square-root short-rate diffusion, analytical moments and zero-coupon bond pricing, Monte Carlo simulation.
- **Hull–White 1F:** time-dependent drift calibrated to an initial discount curve, analytical bond pricing, Monte Carlo simulation, and European zero-coupon bond option pricing.

Monte Carlo implementations include configurable random seeds, path counts, time steps, and thread counts, along with price estimates, standard errors, and confidence intervals. A standalone Vasicek Monte Carlo benchmark is also included. The simulation schemes and their discretization limitations differ by model; numerical estimates should not be treated as exact simply because the underlying short-rate transition can be sampled exactly.

### Volatility and option pricing

The library supports Black–76 and Bachelier formulas, numerical implied-volatility inversion, and an expiry/strike volatility grid. The surface offers two interpolation choices: **linear implied volatility** and **linear total variance**. Surface-based pricing overloads are provided for selected caplet/floorlet, cap/floor, and swaption pricers.

The current volatility surface is a **two-dimensional expiry–strike grid**. It is not a full swaption volatility cube indexed by option expiry, underlying swap tenor, and strike.

## Repository Layout

```text
include/fixedincome/
  core/          Dates, calendars, day counts, schedules
  cashflows/     Coupons, redemptions, cash flows
  curves/        Curve abstractions, interpolation, bootstrapping
  market/        Deposit/FRA/swap/OIS quote helpers
  instruments/   Bonds, FRAs, swaps, caps/floors, swaptions, bond options
  pricing/       Instrument pricers and Black/Bachelier models
  risk/          Bucketed DV01
  volatility/    Implied volatility and volatility surfaces
  models/        Vasicek, CIR, Hull–White, Monte Carlo
  numerical/     Root solving and interpolation
src/             Corresponding implementations
tests/           Standalone unit-test and benchmark executables
CMakeLists.txt
```

## Build

**Requirements:** CMake 3.20+, a C++20-capable compiler, and standard C++ threading support. No third-party quantitative-finance library is required by the project source.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

This builds the `fixedincome` library and separate executables for source files matching `tests/test_*.cpp` and `tests/benchmark_*.cpp`.

**Running tests:** The current CMake configuration builds individual test executables but does **not** register them with CTest. Run the relevant generated executable directly; its location depends on the generator and platform. For example, with a single-configuration generator:

```bash
./build/test_HullWhiteBondOptionPricer
./build/test_SwapPricer_multi_curve
./build/test_HullWhiteMonteCarlo
```

On Visual Studio/multi-configuration builds, executables are typically under a configuration subdirectory such as `build/Release/` and have a `.exe` extension.

Some Monte Carlo tests and benchmarks can be computationally expensive. Run them separately from the fast pricing/convention checks.

## Numerical Validation

The `tests/` directory contains standalone checks covering, among other topics:

- Curve and convention calculations, cash-flow and bond valuation.
- Bootstrapping and single-/multi-curve swap pricing.
- Cap/floor and swaption pricing identities, including put–call parity.
- Implied-volatility recovery and volatility-surface interpolation.
- Vasicek, CIR, and Hull–White analytical bond prices and Monte Carlo comparisons.
- Hull–White bond-option put–call parity and deterministic/boundary cases.
- Monte Carlo sampling uncertainty, time-step/path-count experiments, and a multithreaded performance benchmark.

These are **project-level tests and numerical experiments**, not a claim of comprehensive market-data validation, production-grade accuracy, or formal verification. In particular, Monte Carlo confidence intervals describe sampling uncertainty and do not automatically account for discretization bias.

## Design Notes and Scope

- **Modular structure:** financial instruments, market quote helpers, curves, pricing algorithms, and models are organized separately.
- **Modern C++:** C++20, STL containers, polymorphic curve interfaces, and standard-library random number generation/threading.
- **Explicit assumptions:** numerical model parameters, curve choices, and volatility conventions matter to the results. Black and normal volatilities are not interchangeable.
- **Time representation:** much of the pricing/model layer uses year-fraction times; the convention layer provides calendar dates, day-count rules, and schedules.
- **Market scope:** this is a learning/research library. It does not currently provide live market-data ingestion, trade lifecycle management, exchange connectivity, or production calibration workflows.
- **Hull–White:** the one-factor model fits the supplied initial discount curve; its Monte Carlo implementation uses time discretization for discount-factor path integration.
- **CIR:** the implementation should be evaluated with attention to numerical scheme and parameter constraints, particularly around the nonnegative short-rate boundary.

## Potential Extensions

Future work may include:

1. Jamshidian decomposition for coupon-bond options and Hull–White swaption pricing.
2. Hull–White tree methods, Bermudan exercise, and model calibration to option quotes.
3. More complete market conventions, curve construction, and calibration workflows.
4. Improved stochastic-integral simulation, regression/performance testing, and reproducible benchmark reporting.
5. Market-data-driven pricing examples and a more comprehensive automated test suite.

## Motivation

I built this library to deepen my understanding of **fixed-income quantitative research and front-office pricing** by implementing the mathematics and numerical methods directly in C++. It complements my separate Python Option Pricing Library and reflects an emphasis on numerical modeling, stochastic processes, computational finance, and testable software design.

---

**Disclaimer:** For educational, research, and portfolio demonstration purposes. Not intended for live trading, investment decisions, or production risk management without further validation.
