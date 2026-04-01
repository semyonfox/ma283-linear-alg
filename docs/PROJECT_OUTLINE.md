# MA283 Project Outline - C++ Spectral Rail Network Analysis

Module: MA283 Introduction to Linear Algebra (University of Galway)
Lecturer: Rachel Quinlan
Course notes: https://rkq.ie/linear-algebra

## Aim

Use linear algebra to analyse a train network as a graph, then explain the
math clearly in the project note.

Core questions:

- How connected is the network?
- Which edges or stations act as bottlenecks?
- How do spectral metrics change under simple what-if edits?

## Current Project Reality

- Language: C++17
- Matrix class exists and is being extended
- RailNetwork files are scaffolded and ready for implementation
- Docs are kept in sync with what is actually in the repo

## Mathematical Pipeline

1. Build graph representation from station and edge data.
2. Construct adjacency matrix `A`.
3. Construct degree matrix `D`.
4. Compute Laplacian `L = D - A`.
5. Compute spectral quantities from `L`:
   - smallest eigenvalues,
   - `lambda_2` (algebraic connectivity),
   - Fiedler vector (eigenvector for `lambda_2`).
6. Cluster stations by sign (or threshold) of Fiedler vector entries.
7. Run simple scenario comparisons by changing edge weights.

## Stretch Metrics

Optional advanced additions:

- eigenvector centrality on `A`
- effective resistance via Laplacian pseudoinverse
- Kirchhoff index as global robustness score

## Practical Deliverables

- `src/main.cpp`: runnable demo and CLI output
- `clusters.csv`: station and cluster assignment
- `metrics.csv`: spectral metrics per scenario
- `note.pdf`: concise explanation from matrix setup to interpretation

## Suggested Scope Tiers

Tier 1 (solid):

- build `A`, `D`, `L`
- compute and explain `lambda_2`
- produce one clustering result

Tier 2 (strong):

- Tier 1 plus centrality ranking
- one bottleneck what-if comparison

Tier 3 (stretch):

- Tier 2 plus effective resistance / Kirchhoff index
- two scenario comparisons with interpretation

## Report Arc

Recommended order for the written note:

1. graph model and matrix definitions
2. Laplacian properties
3. `lambda_2` as connectivity measure
4. Fiedler vector and clustering intuition
5. Irish network interpretation and limits

Keep the writeup focused on understanding and decisions, not only outputs.
