# Ireland Rail Spectral Analysis

MA283 linear algebra project analyzing the Irish rail network using spectral graph theory.

## Key Finding

The Irish rail network breaks into **12 disconnected regional clusters**:

- Dublin and northeastern branches
- Belfast (separate region)
- Cork and southern branches
- Several isolated rural branches

**lambda2(L) = 0** confirms this mathematically - the network is not globally connected.
**Removing 10% of critical edges causes fragmentation to double** (12 to 25 components).

## Quick Start

```bash
make clean && make
make test
make run_tests
./build/rail_analysis data/stations.csv data/edges.csv
python3 scripts/plot_results.py
tectonic REPORT.tex
```

## Data

Uses verified Irish rail topology from OpenStreetMap with 210 edges connecting 167 stations.

- `data/stations.csv` - verified station locations
- `data/edges.csv` - real rail edges with confidence scores

Each edge has a composite confidence score (0.0-1.0) based on geometry verification.

## Results

- `results/metrics.csv` - spectral metrics (components, eigenvalues, cycle rank)
- `results/component_metrics.csv` - per-connected-component spectral metrics
- `results/clusters.csv` - Fiedler-based 2-way clustering
- `results/*.png` - visualization plots

## Mathematics

For adjacency matrix A, degree matrix D, and Laplacian L = D - A:

- **lambda2(L)** = algebraic connectivity (0 if disconnected, >0 if connected)
- **c = n - rank(L)** = number of components
- **beta = m - n + c** = cycle rank (redundancy measure)

Key insight: These formulas turn graph questions into linear algebra answers.

## Project Structure

```
include/          # Headers for Matrix, RailNetwork, Analysis, Outputs modules
src/              # Implementation of modules + main orchestration
tests/            # Unit tests for Matrix and RailNetwork
scripts/          # Plotting and analysis scripts
data/             # Input: stations and edges CSV
results/          # Output: metrics, clusters, figures
REPORT.tex        # Final submission document source
REPORT.pdf        # Final submission document
```

## Documentation

- `docs/PROJECT_OUTLINE.md` - overview
- `docs/SUBMISSION_CHECKLIST.md` - status
- `DATA_QUALITY_ANALYSIS.md` - how data was verified

## Course Context

- Module: MA283 Introduction to Linear Algebra
- Lecturer: Rachel Quinlan
- Concept: Spectral graph theory via Laplacian eigenvalues
