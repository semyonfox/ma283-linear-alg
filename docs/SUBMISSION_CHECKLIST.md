# MA283 Submission Checklist

Deadline target: 2026-04-02
**Status: COMPLETE**

## Code and Build

- [x] `make clean && make` succeeds
- [x] `make test && make run_tests` succeeds
- [x] `make run` prints spectral metrics
- [x] `./build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv` runs scenario analysis

## Inputs and Outputs

- [x] `data/stations.csv` present (and stations_service_clean.csv variants)
- [x] `data/edges_service_clean.csv` present and valid
- [x] `results/clusters.csv` generated with Fiedler-based assignments
- [x] `results/metrics.csv` generated with spectral metrics per dataset
- [x] `results/fig_connectivity_comparison.png` generated
- [x] `results/fig_fiedler_distribution.png` generated

## Writeup

- [x] `note.pdf` includes A, D, L matrix definitions (note.tex lines 36-40)
- [x] `note.pdf` explains Fiedler clustering and scenario results in plain language (sections 5-8)
- [x] data sources, methodology, and limitations cited

## Reproducibility

- [x] `make clean && make && make test && make run_tests`
- [x] `make run` (proximity mode)
- [x] `./build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv` (service mode)
- [x] `python3 scripts/plot_results.py` (generate PNG figures)
- [x] `pdflatex note.tex` (compile report)

## Code Structure

- [x] Modular architecture: Analysis, IO, Outputs, RailNetwork, Matrix
- [x] main.cpp is thin orchestration only
- [x] Build system wired for all modules (Makefile, CMakeLists.txt)

## Canvas Submission

- [ ] upload project artifact for MA283 optional project
- [ ] confirm upload receipt before deadline
