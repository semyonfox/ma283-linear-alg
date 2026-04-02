# Ireland Rail Spectral Analysis

MA283 linear algebra project analyzing the Irish rail network using spectral graph theory.

## Key Finding

The Irish rail network breaks into **12 disconnected regional clusters**:
- Dublin and northeastern branches
- Belfast (separate region)
- Cork and southern branches
- Several isolated rural branches

**λ₂(L) = 0** confirms this mathematical—the network is not globally connected.
**Removing 10% of critical edges causes fragmentation to double** (12 → 25 components).

## Quick Start

```bash
make clean && make
make test
./build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv
python3 scripts/plot_results.py
pdflatex note.tex
```

## Data

Uses verified Irish rail topology from OpenStreetMap with 210 edges connecting 167 stations.

- `data/stations_service_clean.csv` - verified station locations
- `data/edges_service_clean.csv` - real rail edges with confidence scores

Each edge has a composite confidence score (0.0-1.0) based on geometry verification.

## Results

- `results/metrics.csv` - spectral metrics (components, eigenvalues, cycle rank)
- `results/clusters.csv` - Fiedler-based 2-way clustering
- `results/*.png` - visualization plots

## Mathematics

For adjacency matrix A, degree matrix D, and Laplacian L = D - A:

- **λ₂(L)** = algebraic connectivity (0 if disconnected, >0 if connected)
- **c = n - rank(L)** = number of components
- **β = m - n + c** = cycle rank (redundancy measure)

Key insight: These formulas turn graph questions into linear algebra answers.

## Project Structure

```
include/          # Headers for Matrix, RailNetwork, Analysis, IO, Outputs modules
src/              # Implementation of modules + main orchestration
tests/            # Unit tests for Matrix and RailNetwork
scripts/          # Plotting and analysis scripts
data/             # Input: stations and edges CSV
results/          # Output: metrics, clusters, figures
note.tex          # LaTeX writeup
note.pdf          # Compiled report
```

## Documentation

- `docs/PROJECT_OUTLINE.md` - overview
- `docs/SUBMISSION_CHECKLIST.md` - status
- `DATA_QUALITY_ANALYSIS.md` - how data was verified

## Course Context

- Module: MA283 Introduction to Linear Algebra
- Lecturer: Rachel Quinlan
- Concept: Spectral graph theory via Laplacian eigenvalues

