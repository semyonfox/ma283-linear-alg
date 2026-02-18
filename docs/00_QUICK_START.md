# Quick Start Guide

Get the project running in 30 minutes.

---

## Prerequisites

```bash
# Verify C++17
g++ --version
# Should show g++ 9.0 or later

# Verify Make
make --version
```

---

## Step 1: Clone & Setup (5 min)

```bash
cd /home/semyon/code/university/ma283-linear-alg

# Check directory structure
tree -L 2
# or
ls -la
```

---

## Step 2: Test the Matrix Class (10 min)

```bash
# Build everything
make clean
make

# You should see:
# g++ -std=c++17 -O2 ... compiling src/Matrix.cpp
# g++ -std=c++17 -O2 ... compiling src/RailNetwork.cpp
# g++ -std=c++17 -O2 ... linking rail_analysis
# ✓ Build complete
```

---

## Step 3: Run Tests (5 min)

```bash
# Build tests
make test

# Run matrix tests
./build/test_matrix

# Expected output:
# === Testing Matrix Class ===
# Test 1: Basic Matrix Operations
# Matrix A (2 x 2):
#        4       1
#        1       3
# 
# Test 2: Matrix Multiplication (A * A)
# A² (2 x 2):
#       17       7
#        7      10
# 
# Test 3: Rank Computation
# Rank of B: 1 (expected: 1) ✓
#
# Test 4: Power Iteration
# Power iteration converged in 8 iterations. λ = 4.23607 ✓
```

---

## Step 4: Review Project Structure (5 min)

```bash
# View docs
ls docs/

# Read the full specification
cat docs/01_PROJECT_SPEC.md | less

# View implementation skeleton
cat docs/03_CPP_IMPLEMENTATION.md | less
```

---

## Step 5: Get Real Data (Next)

See **[04_DATA_SOURCES.md](04_DATA_SOURCES.md)** for how to fetch Irish rail data from Overpass API.

---

## Troubleshooting

### Build fails with "no such file or directory"

```bash
# Ensure you're in the right directory
pwd
# Should output: /home/semyon/code/university/ma283-linear-alg

# Rebuild from scratch
make clean
make
```

### Compilation errors about C++17

```bash
# Check your g++ version
g++ --version

# If too old, use system compiler or install newer GCC
# For Arch:
sudo pacman -S gcc
```

### Test executable not found

```bash
# Ensure tests were built
make test

# Check if build/ directory exists
ls -la build/

# Run test directly
./build/test_matrix
```

---

## Next Steps

1. ✅ You've built the Matrix class
2. ✅ You've verified eigenvalue algorithms work
3. ⏭️ **Next:** Get real data from Overpass API (see [04_DATA_SOURCES.md](04_DATA_SOURCES.md))
4. ⏭️ Load data and run spectral analysis
5. ⏭️ Generate results and write report

---

## File Reference

- **Source code:** `src/Matrix.cpp`, `src/RailNetwork.cpp`, `src/main.cpp`
- **Headers:** `include/Matrix.hpp`, `include/RailNetwork.hpp`
- **Build:** `Makefile` (for building)
- **Tests:** `tests/test_matrix.cpp`

---

**Total time: ~30 minutes to verify everything works.**

Next read: [01_PROJECT_SPEC.md](01_PROJECT_SPEC.md) for full context.
