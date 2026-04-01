# 8-Week Timeline

Practical timeline for finishing the C++ spectral rail project.

## Week 1 - Matrix Foundation

- finalize `Matrix` API
- verify add/subtract/multiply/transpose
- add or fix unit tests in `tests/test_matrix.cpp`

Deliverable: matrix module is stable enough for graph work.

## Week 2 - Core Algorithms

- implement or harden Gaussian elimination rank
- implement or harden power iteration
- validate with small known matrices

Deliverable: rank and dominant eigenvalue routines are trusted.

## Week 3 - Graph Data Load

- prepare `data/stations.csv` and `data/edges.csv`
- implement CSV loading in `RailNetwork`
- add input validation and clear errors

Deliverable: graph data loads into memory correctly.

## Week 4 - Laplacian Pipeline

- build adjacency matrix `A`
- build degree matrix `D`
- compute Laplacian `L = D - A`

Deliverable: end-to-end matrix pipeline from CSV to `L`.

## Week 5 - Spectral Analysis

- estimate key eigen information needed for analysis
- compute `lambda_2` path (or approximation strategy)
- implement Fiedler-based cluster output

Deliverable: first clustering result on project data.

## Week 6 - Scenario Comparison

- add one what-if scenario (edge add/remove or weight change)
- compare metrics before/after
- export concise metrics table

Deliverable: scenario comparison with interpretation.

## Week 7 - Writeup

- draft `note.pdf`
- include definitions, method, results, and limits
- tie directly to MA283 concepts

Deliverable: near-final report draft.

## Week 8 - Polish and Submit

- run clean build from fresh checkout
- verify commands in README are correct
- final proofread and submission

Deliverable: final code + output artefact + note.

## Priority Order If Time Is Tight

1. correct matrix and Laplacian pipeline
2. one valid spectral result
3. short clear report
4. stretch metrics

Do not trade correctness for extra features.
