# Ireland Rail Spectral Analysis

MA283 linear algebra project focused on learning spectral graph theory through a
rail-network case study in C++.

## Current Status

**Project complete and ready for submission.**

- Full C++ implementation with refactored modules (Analysis, IO, Outputs).
- Matrix class with eigenvalue routines; RailNetwork with spectral analysis.
- End-to-end pipeline: build → test → analyze → plot → compile report.
- Outputs: CSV metrics and clusters, PNG figures, and LaTeX-compiled note.pdf.

## Project Goal

Build and explain a linear-algebra pipeline that takes a station graph and
computes useful spectral metrics:

- adjacency matrix `A`
- degree matrix `D`
- Laplacian `L = D - A`
- algebraic connectivity (`lambda_2`)
- Fiedler vector based clustering
- optional centrality and scenario comparison

## Quick Start

```bash
make clean && make
make test
```

Primary docs:

- `docs/PROJECT_OUTLINE.md`
- `PROJECT_SPEC.md`
- `docs/05_ALGORITHMS.md`

## Repository Layout

```text
ma283-linear-alg/
├── include/
│   ├── Matrix.hpp
│   ├── RailNetwork.hpp
│   ├── Analysis.hpp
│   ├── IO.hpp
│   └── Outputs.hpp
├── src/
│   ├── Matrix.cpp
│   ├── RailNetwork.cpp
│   ├── Analysis.cpp
│   ├── IO.cpp
│   ├── Outputs.cpp
│   └── main.cpp
├── tests/
│   ├── test_matrix.cpp
│   └── test_rail_network.cpp
├── scripts/
│   └── plot_results.py
├── data/
│   ├── stations.csv
│   ├── edges_service_clean.csv
│   └── README.md
├── results/
│   ├── metrics.csv
│   ├── clusters.csv
│   ├── fig_connectivity_comparison.png
│   └── fig_fiedler_distribution.png
├── docs/
│   ├── 00_QUICK_START.md
│   ├── PROJECT_OUTLINE.md
│   ├── SUBMISSION_CHECKLIST.md
│   └── ...
├── note.tex
├── note.pdf
├── PROJECT_SPEC.md
├── Makefile
└── CMakeLists.txt
```

## Course Context

- Module: MA283 Introduction to Linear Algebra
- Lecturer: Rachel Quinlan
- Notes: `https://rkq.ie/linear-algebra`

## Notes

- Keep the writeup focused on mathematical understanding, not just outputs.
- Cite all external references and any AI assistance used.
