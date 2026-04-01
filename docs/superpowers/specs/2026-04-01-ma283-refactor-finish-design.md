# MA283 rail project refactor and finish design

Date: 2026-04-01
Status: approved for implementation
Owner: project workspace

## 1) goals

- deep refactor the C++ codebase so responsibilities are clear and maintainable
- finish the project to a submission-ready state for MA283
- produce visual outputs (png graphs) for lecturer-facing evidence; csv outputs remain the fallback
- fully update the report so it explains the linear algebra and matches current outputs

## 2) non-goals

- no full rewrite of matrix algorithms from scratch unless required for correctness
- no dependency on heavyweight plotting stacks beyond a small python script
- no expansion to tier-3 metrics (effective resistance, kirchhoff index) in this pass

## 3) current-state pain points

- `src/main.cpp` mixes orchestration, scenario logic, csv parsing, and output concerns
- output generation and analysis are tightly coupled, making extension hard
- report is useful but must be synchronized exactly with latest data pipeline and figures
- there is no dedicated plotting pipeline yet for consistent lecturer-ready visuals

## 4) target architecture

Keep `Matrix` and `IrelandRail` as core domain objects, then split pipeline concerns into focused units.

### 4.1 code modules

- core math:
  - `include/Matrix.hpp`, `src/Matrix.cpp`
- rail model:
  - `include/RailNetwork.hpp`, `src/RailNetwork.cpp`
- analysis domain (new):
  - `include/Analysis.hpp`, `src/Analysis.cpp`
  - owns dataset metrics structs and scenario execution helpers
- io/parsing (new):
  - `include/IO.hpp`, `src/IO.cpp`
  - csv file parsing and filesystem checks
- outputs (new):
  - `include/Outputs.hpp`, `src/Outputs.cpp`
  - writes stable csv artifacts with fixed schema and precision
- app entrypoint:
  - `src/main.cpp` becomes thin orchestration only

### 4.2 data flow

1. parse args and validate input file availability
2. run one of two analysis modes:
   - proximity mode (all, dart, non-dart)
   - service-edge mode (baseline vs top-10pct edge removal)
3. compute metrics and fiedler-derived clusters
4. write canonical csvs to `results/`
5. optionally invoke plotting script (or run separately)
6. compile report from the generated artifacts

## 5) outputs and visual plan

### 5.1 canonical csv outputs

- `results/metrics.csv`
- `results/clusters.csv`
- optional: `results/station_metrics.csv` if per-station ranking is added in this refactor

### 5.2 visual outputs (python)

Add a small script, e.g. `scripts/plot_results.py`, using matplotlib.

Input: csv outputs above.

Output pngs:

- `results/fig_connectivity_comparison.png`
  - compare components, isolated stations, and lambda_2 across datasets
- `results/fig_scenario_impact.png`
  - baseline vs removal scenario deltas
- `results/fig_fiedler_distribution.png`
  - fiedler-value distribution and sign split

Fallback: if python/matplotlib is unavailable, project remains valid with csv outputs only.

## 6) report update plan

Update `note.tex` so every section maps directly to current code behavior and generated files.

Required sections:

1. problem framing in graph terms
2. matrix definitions and spectral quantities (`A`, `D`, `L`, rank relation, `lambda_2`, fiedler vector)
3. data sources and cleaning rationale (raw vs cleaned service data)
4. experiment design and scenarios
5. results tables and figure interpretation
6. limitations and future work
7. reproducibility commands (build, test, run, plot, pdf compile)

Constraint: no stale numbers; all reported values must come from current run artifacts.

## 7) testing and verification

Verification commands expected in the refactor:

- `make clean && make`
- `make test && make run_tests`
- `make run`
- `build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv`
- `python3 scripts/plot_results.py` (or documented equivalent)
- `pdflatex note.tex` (possibly twice for references)

Success criteria:

- all commands above succeed (except plotting gracefully skipped if dependency missing)
- csv outputs are deterministic and parseable
- png figures generated and readable if plotting is enabled
- report pdf builds and matches current outputs

## 8) implementation sequence

1. refactor C++ into modules without changing intended analysis behavior
2. keep tests green, then add/adjust tests for moved logic if needed
3. add plotting script and wire docs/make target for it
4. regenerate outputs and verify visual files
5. rewrite report and compile pdf
6. final verification pass on all commands

## 9) risks and mitigations

- risk: refactor changes numerical outputs unintentionally
  - mitigation: preserve algorithms, compare metrics before/after, keep tolerance checks
- risk: plotting dependency not present on target machine
  - mitigation: csv-first pipeline and explicit fallback note
- risk: report/data mismatch
  - mitigation: regenerate artifacts immediately before final report build

## 10) definition of done

The project is done when:

- codebase is modularized and easier to maintain
- analysis runs end-to-end for both modes
- outputs include lecturer-ready visuals (or csv fallback if unavailable)
- report is fully updated, math-forward, and reproducible
- tests and build pass cleanly
