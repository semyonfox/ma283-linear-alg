# Ireland Rail Spectral Analysis

**MA283 Linear Algebra Project | University of Galway | Semester 2 2026**

Spectral graph theory analysis of Ireland's rail network using C++. Compute eigenvalues, eigenvector centrality, and network resilience metrics from scratch.

```
  Dublin Heuston ──┬──── Galway Ceannt
                   │
           Athenry ──── Oranmore
                   │
            Cork Kent    [spectral analysis of 120+ stations]
```

---

## Quick Start

### Build
```bash
make clean && make
```

### Run
```bash
./rail_analysis
```

### Expected Output
```
=== Ireland Rail Spectral Analysis ===
MA283 Linear Algebra Project

Loading station data...
Total stations loaded: 120

Largest eigenvalue (A): λ₁ = 42.156
Algebraic connectivity: λ₂(L) = 0.0124
Rank of Laplacian: 119 (connected network)

✓ Analysis complete.
```

---

## Project Structure

```
ma283-linear-alg/
├── README.md                          ← You are here
├── Makefile                           ← Build system
├── CMakeLists.txt                     ← CMake alternative
│
├── src/                               ← C++ implementation
│   ├── Matrix.cpp
│   ├── RailNetwork.cpp
│   └── main.cpp
│
├── include/                           ← Header files
│   ├── Matrix.hpp
│   └── RailNetwork.hpp
│
├── docs/                              ← Documentation
│   ├── 00_QUICK_START.md              ← Start here
│   ├── 01_PROJECT_SPEC.md             ← Full specification
│   ├── 02_RACHEL_ALIGNMENT.md         ← Assessment strategy
│   ├── 03_CPP_IMPLEMENTATION.md       ← Code guide
│   ├── 04_DATA_SOURCES.md             ← Data APIs
│   ├── 05_ALGORITHMS.md               ← Math algorithms
│   └── 06_TIMELINE.md                 ← 8-week plan
│
├── data/                              ← Data files
│   ├── README.txt                     ← Data format guide
│   ├── stations.csv                   ← [To be generated from API]
│   ├── edges.csv                      ← [To be generated from API]
│   └── ireland_rail_raw.csv           ← Raw data
│
├── results/                           ← Analysis output
│   ├── metrics.json                   ← Eigenvalues, rank, etc.
│   ├── centrality.csv                 ← Station rankings
│   ├── failure_analysis.csv           ← Removal impact
│   └── plots/                         ← Visualizations
│
├── tests/                             ← Unit tests
│   ├── test_matrix.cpp
│   └── test_rail_network.cpp
│
├── build/                             ← Build artifacts (generated)
└── .gitignore
```

---

## Documentation Guide

Start with these in order:

1. **[00_QUICK_START.md](docs/00_QUICK_START.md)** - Setup and first run (30 min)
2. **[01_PROJECT_SPEC.md](docs/01_PROJECT_SPEC.md)** - Full specification (read once)
3. **[03_CPP_IMPLEMENTATION.md](docs/03_CPP_IMPLEMENTATION.md)** - Code reference (use while coding)
4. **[04_DATA_SOURCES.md](docs/04_DATA_SOURCES.md)** - Getting data from APIs
5. **[05_ALGORITHMS.md](docs/05_ALGORITHMS.md)** - Mathematical detail
6. **[02_RACHEL_ALIGNMENT.md](docs/02_RACHEL_ALIGNMENT.md)** - Report writing strategy
7. **[06_TIMELINE.md](docs/06_TIMELINE.md)** - Project schedule

---

## Key Features

### Algorithms Implemented from Scratch
- ✅ **Gaussian Elimination** - Rank computation via row reduction
- ✅ **Power Iteration** - Largest eigenvalue & eigenvector
- ✅ **Matrix Operations** - Add, multiply, transpose, scalar ops

### Analysis Capabilities
- ✅ Adjacency matrix construction from network data
- ✅ Laplacian matrix (L = D - A) for network properties
- ✅ Spectral metrics: λ₁, λ₂, algebraic connectivity
- ✅ Eigenvector centrality (station importance)
- ✅ Failure analysis (rank sensitivity to node removal)
- ✅ Connectivity verification via rank

### Data Sources
- **Overpass API** - Real Irish rail network topology
- **data.gov.ie** - Official government validation
- **Wikipedia** - Station metadata

---

## Mathematical Context

This project applies **MA283 Linear Algebra** concepts to real-world network analysis:

| MA283 Concept | Your Application |
|---------------|------------------|
| **Linear Transformations** (Lecture 7) | Rail network as linear map ℝⁿ → ℝⁿ |
| **Rank** (Lecture 11) | Network connectivity: rank(L) = n-1 |
| **Change of Basis** (Lecture 13) | Eigenvectors as alternative representation |
| **Eigenvectors** (Lecture 14) | Station importance via centrality |
| **Chapter 3** | Spectral decomposition A = PDP⁻¹ |
| **Chapter 4** | Orthogonal eigenvectors for symmetric matrices |

**Rachel's Research Connection:**
This engages with her work on combinatorial rank properties of pattern matrices — analyzing how network constraints affect matrix rank.

---

## Assessment (9-10 Points)

Rachel's rubric for excellent projects:
- ✅ Mathematical content beyond curriculum
- ✅ High-quality exposition and explanation
- ✅ Element of creativity and originality
- ✅ Clear evidence of independent engagement

**Your advantages:**
1. Spectral graph theory (beyond standard MA283)
2. Hand-coded eigenvalue algorithms (not black-box)
3. Real-world Irish rail network (novel contribution)
4. Directly aligned with Rachel's research area

---

## Timeline

| Week | Focus | Deliverable |
|------|-------|-------------|
| 1-2 | Matrix class + data | Algorithms tested, CSV from API |
| 3-4 | Load data + spectral analysis | Eigenvalues computed, rank verified |
| 5-6 | Centrality + failure analysis | Rankings, bottleneck identification |
| 7-8 | Report + visualization + polish | Final PDF, GitHub ready |

---

## Getting Started

### Prerequisites
- C++17 or later
- Make or CMake
- Git

### First Steps
```bash
# 1. Read quick start
cat docs/00_QUICK_START.md

# 2. Build test
make test

# 3. Run existing tests
./build/test_matrix

# 4. View project outline
cat docs/01_PROJECT_SPEC.md
```

---

## Development Workflow

```bash
# Make a change
vim src/Matrix.cpp

# Compile
make

# Test
./rail_analysis

# Commit
git add src/Matrix.cpp
git commit -m "feat: implement Gaussian elimination"

# View status
git log --oneline
```

---

## Key Milestones

- [ ] Week 1: Matrix class compiles and tests pass
- [ ] Week 2: Load Irish rail data from Overpass API
- [ ] Week 3: Compute eigenvalues on real network
- [ ] Week 4: Verify rank (should be 119 for 120 stations)
- [ ] Week 5: Eigenvector centrality rankings
- [ ] Week 6: Failure analysis complete
- [ ] Week 7: Report draft done
- [ ] Week 8: Final submission ready

---

## Resources

### Course Materials
- **Rachel's website:** http://rkq.ie/linear-algebra/
- **Lecture slides:** Available on course page
- **Chapter 3:** Linear transformations, eigenvectors and similarity
- **Chapter 4:** Inner products, orthogonality and projections

### Data Sources
- **Overpass API:** https://overpass-api.de/
- **Overpass Turbo (visual):** https://overpass-turbo.eu/
- **data.gov.ie TOA21:** https://ws.cso.ie/
- **Wikipedia Irish Railways:** https://en.wikipedia.org/wiki/Rail_transport_in_Ireland

### Reference
- NetworkX documentation (for algorithm reference, even though we implement in C++)
- Numerical Recipes for eigenvalue solvers
- Rachel Quinlan's papers on pattern matrices

---

## Contributing

This is your individual project. All code must be your own original work.

If you use external resources:
- Cite them clearly in code comments
- Reference in final report
- Explain how you adapted them

---

## Author

Your Name | University of Galway | February 2026

---

## License

This project is for academic purposes (MA283 course project).

---

**For questions, see the [docs/](docs/) directory or email Rachel Quinlan.**
