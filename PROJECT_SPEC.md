===============================================================================
MA283 LINEAR ALGEBRA PROJECT SPEC (CURRENT)
===============================================================================

Project: Spectral analysis of a rail network in C++
Module: MA283 Introduction to Linear Algebra
Institution: University of Galway
Lecturer: Rachel Quinlan

===============================================================================
PROJECT GOAL
===============================================================================

Build a clear, explainable spectral graph workflow on a train network.

Primary learning outcomes:

1. Represent a network with matrices (A, D, L)
2. Compute and interpret eigen-information from L
3. Use lambda_2 and Fiedler vector for connectivity and clustering
4. Compare network scenarios using spectral metrics

===============================================================================
IMPLEMENTATION TARGET (C++)
===============================================================================

Language: C++17
Build: Make and CMake

Core code paths:

- include/Matrix.hpp
- src/Matrix.cpp
- include/RailNetwork.hpp
- src/RailNetwork.cpp
- src/main.cpp

===============================================================================
MATH CORE
===============================================================================

Given graph G = (V, E):

- Adjacency matrix A
- Degree matrix D
- Laplacian L = D - A

Spectral focus:

- lambda_1 = 0 baseline property of Laplacian
- lambda_2 (algebraic connectivity)
- Fiedler vector v_2 for partitioning/clustering

Optional advanced metrics:

- eigenvector centrality from A
- effective resistance via L+
- Kirchhoff index for global robustness

===============================================================================
DATA EXPECTATION
===============================================================================

Input files (when available):

- data/stations.csv
- data/edges.csv

This repository currently keeps only documentation in data/.
Processed CSV files are expected to be generated or added later.

===============================================================================
MINIMUM DELIVERABLES
===============================================================================

Code:

- runnable C++ program
- matrix and rail network modules
- basic tests

Output artefacts:

- clusters.csv (or equivalent cluster output)
- metrics.csv (or equivalent scenario table)
- short mathematical note (note.pdf)

===============================================================================
SUCCESS CRITERIA
===============================================================================

1. Program runs end-to-end on a non-trivial graph.
2. Mathematical outputs are interpreted in plain language.
3. Note explains why the method works, not only what was computed.
4. Sources and assistance are clearly cited/disclosed.

===============================================================================
SCOPE TIERS
===============================================================================

Tier 1:

- A, D, L construction
- lambda_2 and one clustering result

Tier 2:

- Tier 1 plus centrality ranking
- one bottleneck scenario comparison

Tier 3:

- Tier 2 plus effective resistance/Kirchhoff index
- multiple scenario comparisons with interpretation

===============================================================================
END OF SPEC
===============================================================================
