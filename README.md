# FixedIncomeLibrary

A C++20 library for fixed-income pricing, yield curve construction, and interest rate risk analysis.

The project focuses on building the components of a rates pricing workflow from the ground up: market quotes are used to construct curves, curves are used to value instruments, and changes in market quotes are propagated through curve rebuilding and repricing.

This is an ongoing personal project. The current implementation uses simplified conventions and synthetic market data in its examples and tests.

## Implemented features

**Dates and cash flows**
- Date arithmetic, business-day adjustment, calendars, day-count conventions, and schedule generation
- Fixed-rate coupons, redemptions, and fixed-rate bonds

**Bond pricing**
- Clean and dirty prices, accrued interest, and yield to maturity
- Macaulay and modified duration, and convexity

**Yield curves**
- Discount-factor, zero-rate, and log-linear discount-factor interpolation
- Curve bootstrapping from deposits, FRAs, and swaps
- OIS discount curve construction
- Separate discount and projection curves for multi-curve valuation

**Interest rate instruments**
- FRA, interest rate swap, and overnight index swap valuation
- Black-76 pricing for caplets and floorlets
- Cap and floor pricing from individual option periods

**Risk**
- Parallel zero-rate curve shifts
- Market-quote bucketed DV01 using bump, rebootstrap, and reprice
- Separate sensitivity calculations for discount and projection curve inputs

**Numerical utilities**
- Bisection root solver
- Linear interpolation

## Project structure

```text
include/fixedincome/   Public headers
src/                   Implementations
tests/                 Standalone test programs
examples/              Examples (work in progress)
CMakeLists.txt          Build configuration
```

## Build

Requires a C++20 compiler and CMake 3.20 or newer.

From the repository root:

```bash
cmake -S . -B build
cmake --build build --config Release
```

The build produces the `fixedincome` library and a separate executable for each `tests/test_*.cpp` file. Tests can be run individually from the build output directory. They are not yet registered with CTest.

## Pricing conventions and scope

- Time-based curve and derivative APIs currently use year fractions represented as `double`.
- Forward rates for FRA and floating-leg pricing use simple compounding with the instrument's accrual factor.
- The Black-76 implementation assumes positive forward rates and strikes.
- Cap/floor pricing takes caplet/floorlet volatilities as inputs; it does not yet calibrate them from quoted cap volatilities.
- Some instrument and settlement conventions are intentionally simplified. The library is not intended for live trading or production valuation.

## Development roadmap

Next areas of development include European swaptions, Bachelier pricing, implied volatility and volatility surfaces, followed by short-rate models such as Vasicek, CIR, and Hull–White.

## Status

Under active development. APIs, conventions, and tests may change as new models and instruments are added.
