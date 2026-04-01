# MA283 RAIL SPECTRAL ANALYSIS - QUICK REFERENCE

## Start

1. Build
   make clean && make

2. Build tests
   make test

3. Read project docs
   - docs/PROJECT_OUTLINE.md
   - PROJECT_SPEC.md
   - docs/05_ALGORITHMS.md

## Core Idea

Graph -> matrices -> spectrum

- adjacency A
- degree D
- Laplacian L = D - A
- lambda_2 for connectivity strength
- Fiedler vector for clustering

## Current Repo Status

- Matrix module exists and is active work
- RailNetwork module is scaffolded
- data files are expected to be added/generated

## Useful Make Targets

- make
- make test
- make run
- make run_tests
- make clean
- make help

## Course Context

- module: MA283 Introduction to Linear Algebra
- lecturer: Rachel Quinlan
- notes: https://rkq.ie/linear-algebra

## Reminder

Keep outputs and report aligned with what is actually implemented.
