[![CI](https://github.com/theDeveloperShoon/ibkr_sma_algorithm/actions/workflows/ci.yml/badge.svg)](https://github.com/theDeveloperShoon/ibkr_sma_algorithm/actions/workflows/ci.yml)
[![Coverage Status](https://coveralls.io/repos/github/theDeveloperShoon/ibkr_sma_algorithm/badge.svg)](https://coveralls.io/github/theDeveloperShoon/ibkr_sma_algorithm)

# IBKR_SMA_STRATEGY
Author: [Sean Cotter](https://github.com/theDeveloperShoon)


IBKR_SMA_STRATEGY is a cross-platform simple moving average (SMA) backtester integration 
implemented in modern C++ (C++23). The repository contains a deterministic backtester for the 
SMA strategy, a CSV input loader, and deterministic trade logging.

## Features

* **Backtester (C++23)** with configurable parameters for the SMA strategy
* **CSV dataset loader** with (example dataset(s) under `apps/`) and deterministic portfolio simulation with order 
execution and PnL calculation (sample output `console_output.txt`)
* **Cross-Platform Builds & CI**, unified `CMakePresets.json` workflow using Ninja and `vcpkg` git submodule (`vcpkg.json` manifest
with `x-gha` binary caching)
* **Automated Tests**, using GoogleTest suites ran via CTest presets, outputting JUnit XML for CI and coverage reports
* **Code Coverage**, enabled by using `ENABLE_COVERAGE` CMake option, which instruments the code for coverage analysis via `lcov` (Linux only)
* **Package Management**, using `vcpkg` in manifest mode for dependency management.

## Getting Started

### Prerequisites

* **CMake 3.25+**
* **Ninja build system**
* **Compiler:** MSVC x64 (Windows) or GCC/Clang (Linux/macOS)
* **`lcov`** for coverage instrumentation (Linux only)

### Installing

#### #1. Clone the repository with the `vcpkg` submodule:

```bash
git clone --recurse-submodules https://github.com/theDeveloperShoon/ibkr_sma_algorithm.git
cd ibkr_sma_algorithm
```

If you already cloned without `--recurse-submodules`, you can initialize the submodule with:
```bash
git submodule update --init --recursive
```

#### #2. Windows: Install `vcpkg` dependencies via the manifest file:

Ensure you are in a **x64** MSVC environment (e.g., `x64 Native Tools Command Prompt for VS 2022` or after running `vcvars64.bat`), then run:
```powershell
# Boostrap vcpkg submodule
.\vcpkg\bootstrap-vcpkg.bat

# Configure, build, and test using CMake presets
cmake --preset windows-release
cmake --build --preset windows-release
ctest --preset windows-release --output-on-failure --output-junit test_results.xml
```

#### #3. Linux: Install `vcpkg` dependencies via the manifest file:
Ensure you are in a **x64** environment, then run:
```bash
# Bootstrap vcpkg submodule
./vcpkg/bootstrap-vcpkg.sh -disableMetrics

# Configure, build, and test using CMake presets
cmake --preset linux-release
cmake --build --preset linux-release
ctest --preset linux-release --output-on-failure --output-junit test_results.xml
```

#### 4. Linux: Generate coverage report (optional)
```bash
sudo apt-get update && sudo apt-get install -y lcov

cmake --preset linux-coverage
cmake --build --preset linux-coverage

# Capture baseliune (before running tests)
mkdir -p out/build/linux-coverage/coverage
lcov --capture --initial \
	--directory out/build/linux-coverage \
	--output-file out/build/linux-coverage/coverage/baseline.info \
	--ignore-errors mismatch,inconsistent

# Run Tests
ctest --preset linux-coverage --output-on-failure --output-junit test_results.xml

# capture post-test data, merge, filter, and generate HTML report
lcov --capture \
	--directory out/build/linux-coverage \
	--output-file out/build/linux-coverage/coverage/post_test.info \
	--ignore-errors mismatch,inconsistent

lcov --add-tracefile out/build/linux-coverage/coverage/baseline.info \
	--add-tracefile out/build/linux-coverage/coverage/post_test.info \
	--output-file out/build/linux-coverage/coverage/merged.info \
	--ignore-errors mismatch,inconsistent

lcov --extract out/build/linux-coverage/coverage/merged.info \
	"$PWD/src/*" \
	--output-file out/build/linux-coverage/coverage/filtered.info \
	--ignore-errors mismatch,inconsistent 

genhtml out/build/linux-coverage/coverage/filtered.info \
	--output-directory out/build/linux-coverage/coverage/html
```

## Artifacts & Output Directories

| Artifact | Path | Notes |
| --- | --- | --- |
| Backtest Output | `console_output.txt` | Sample terminal output produced when running the executable |
| Test Results (JUnit XML) | `test_results.xml` | Generated with an absolute `ctest --output-junit` path |
| Benchmarks | `out/build/<preset>/benchmarks/` | JSON/CSV output from Google Benchmark |
| Coverage Report | `out/build/linux-coverage/coverage/` | Contains merged coverage data and the HTML report under `html/` |

## Project Structure

```text
ibkr_sma_algorithm/
├── .github/workflows/   # Windows and Ubuntu CI
├── apps/                # IBKR_SMA_ALGORITHM executable
├── src/                 # SMA, backtesting, core types, and IBKR integration
│   ├── core/
│   ├── backtesting/
│   ├── sma/
│   └── ibkr/
├── tests/
│   ├── unit/
│   └── integration/
├── vcpkg/               # Pinned vcpkg submodule
├── CMakeLists.txt
├── CMakePresets.json    # Cross-platform Ninja + vcpkg presets
└── vcpkg.json           # Manifest dependencies
```

---

## References

- Brock, W., Lakonishok, J., & LeBaron, B. (1992). "Simple Technical Trading Rules and the Stochastic Properties of
Stock Returns". The Journal of Finance, 47(5), 1731-1764.

## License
