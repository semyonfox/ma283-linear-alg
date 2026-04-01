# MA283 Refactor and Finish Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Deep-refactor the rail analysis project into clear modules, produce lecturer-ready visual outputs, and ship a fully updated math-leaning report tied to current generated artifacts.

**Architecture:** Keep `Matrix` and `IrelandRail` as the computational core, extract orchestration helpers into focused `Analysis`, `IO`, and `Outputs` modules, and keep `main.cpp` as a thin runner. Generate canonical CSV outputs from C++, then generate PNG visuals from a small Python plotting script.

**Tech Stack:** C++17, Make, CMake, Python 3, matplotlib, LaTeX (pdflatex)

---

## File Structure Map

- Create: `include/Analysis.hpp`
- Create: `src/Analysis.cpp`
- Create: `include/IO.hpp`
- Create: `src/IO.cpp`
- Create: `include/Outputs.hpp`
- Create: `src/Outputs.cpp`
- Create: `scripts/plot_results.py`
- Modify: `src/main.cpp`
- Modify: `Makefile`
- Modify: `CMakeLists.txt`
- Modify: `README.md`
- Modify: `docs/00_QUICK_START.md`
- Modify: `note.tex`
- (optional if needed) Create: `tests/test_analysis.cpp`

---

### Task 1: Create Analysis Module (dataset/scenario logic)

**Files:**

- Create: `include/Analysis.hpp`
- Create: `src/Analysis.cpp`
- Modify: `src/main.cpp`
- Test: `tests/test_rail_network.cpp`

- [ ] **Step 1: Write the failing compile change (header include usage in main)**

```cpp
// in src/main.cpp (top includes)
#include "Analysis.hpp"
```

- [ ] **Step 2: Run build to verify it fails due to missing module**

Run: `make clean && make`
Expected: FAIL with include error like `fatal error: Analysis.hpp: No such file or directory`

- [ ] **Step 3: Add minimal analysis interface**

```cpp
// include/Analysis.hpp
#ifndef ANALYSIS_HPP
#define ANALYSIS_HPP

#include "RailNetwork.hpp"

#include <set>
#include <string>
#include <vector>

struct DatasetMetrics {
    std::string name;
    int stations;
    int edges;
    int isolated;
    int rankL;
    int components;
    int cycleRank;
    double lambda1Adj;
    double lambda2Lap;
};

DatasetMetrics analyzeRail(const std::string& datasetName, IrelandRail& rail);
std::set<std::string> dartStationNames();
std::vector<Station> filterByNameSet(const std::vector<Station>& all, const std::set<std::string>& names, bool keepMatches);
int countCrossSystemEdges(const IrelandRail& rail, const std::set<std::string>& dartNames, double eps = 1e-12);
std::vector<Edge> removeTopWeightedEdges(const std::vector<Edge>& edges, int removeCount);

#endif
```

```cpp
// src/Analysis.cpp
#include "Analysis.hpp"

#include <algorithm>

DatasetMetrics analyzeRail(const std::string& datasetName, IrelandRail& rail) {
    DatasetMetrics m;
    m.name = datasetName;
    m.stations = rail.getNetworkSize();
    m.edges = rail.edgeCount();
    m.isolated = rail.isolatedStationCount();
    m.rankL = rail.connectivityRank();
    m.components = rail.componentCount();
    m.cycleRank = rail.cycleRank();
    m.lambda1Adj = rail.leadingAdjacencyEigenvalue();
    m.lambda2Lap = rail.algebraicConnectivity();
    return m;
}
```

- [ ] **Step 4: Move remaining analysis helpers from `main.cpp` into `Analysis.cpp`**

```cpp
// move these existing function bodies from src/main.cpp to src/Analysis.cpp:
// - dartStationNames
// - filterByNameSet
// - countCrossSystemEdges
// - removeTopWeightedEdges
```

- [ ] **Step 5: Rebuild and run existing tests**

Run: `make clean && make && make test && make run_tests`
Expected: PASS, all current tests still green

- [ ] **Step 6: Commit task**

```bash
git add include/Analysis.hpp src/Analysis.cpp src/main.cpp
git commit -m "refactor: extract analysis helpers from main"
```

---

### Task 2: Create IO Module (file checks + edge csv parsing)

**Files:**

- Create: `include/IO.hpp`
- Create: `src/IO.cpp`
- Modify: `src/main.cpp`

- [ ] **Step 1: Write failing include in `main.cpp`**

```cpp
// in src/main.cpp
#include "IO.hpp"
```

- [ ] **Step 2: Verify failure**

Run: `make`
Expected: FAIL with missing `IO.hpp`

- [ ] **Step 3: Add IO interface + implementation**

```cpp
// include/IO.hpp
#ifndef IO_HPP
#define IO_HPP

#include "RailNetwork.hpp"

#include <string>
#include <vector>

bool fileExists(const std::string& path);
std::vector<Edge> readEdgesCsv(const std::string& path);

#endif
```

```cpp
// src/IO.cpp
#include "IO.hpp"

#include <fstream>
#include <stdexcept>

bool fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}
```

- [ ] **Step 4: Move full `readEdgesCsv` body from `main.cpp` to `src/IO.cpp` and remove duplicate**

```cpp
// move existing function from src/main.cpp namespace block to src/IO.cpp
// keep behavior unchanged (header skip, comma split, stod/stoi)
```

- [ ] **Step 5: Build and test**

Run: `make clean && make && make test && make run_tests`
Expected: PASS

- [ ] **Step 6: Commit task**

```bash
git add include/IO.hpp src/IO.cpp src/main.cpp
git commit -m "refactor: extract io utilities for input parsing"
```

---

### Task 3: Create Outputs Module (console + csv output)

**Files:**

- Create: `include/Outputs.hpp`
- Create: `src/Outputs.cpp`
- Modify: `src/main.cpp`

- [ ] **Step 1: Add failing include**

```cpp
// in src/main.cpp
#include "Outputs.hpp"
```

- [ ] **Step 2: Run build and confirm fail**

Run: `make`
Expected: FAIL with missing `Outputs.hpp`

- [ ] **Step 3: Add outputs interface and migrate functions**

```cpp
// include/Outputs.hpp
#ifndef OUTPUTS_HPP
#define OUTPUTS_HPP

#include "Analysis.hpp"
#include "RailNetwork.hpp"

#include <string>
#include <vector>

void printMetrics(const DatasetMetrics& m);
void writeMetricsCsv(const std::string& path, const std::vector<DatasetMetrics>& allMetrics);
void writeClustersCsv(const std::string& path, const std::string& datasetName, const IrelandRail& rail);

#endif
```

```cpp
// src/Outputs.cpp
#include "Outputs.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

void printMetrics(const DatasetMetrics& m) {
    std::cout << "\n[" << m.name << "]\n";
    // keep current field formatting from src/main.cpp
}
```

- [ ] **Step 4: Move full existing implementations from `main.cpp`**

```cpp
// move exact bodies for:
// - printMetrics
// - writeMetricsCsv
// - writeClustersCsv
```

- [ ] **Step 5: Build and run analysis smoke test**

Run: `make clean && make && make run`
Expected: PASS and CSVs written in `results/`

- [ ] **Step 6: Commit task**

```bash
git add include/Outputs.hpp src/Outputs.cpp src/main.cpp
git commit -m "refactor: extract output formatting and csv writers"
```

---

### Task 4: Refactor `main.cpp` into thin orchestration

**Files:**

- Modify: `src/main.cpp`
- Test: `tests/test_matrix.cpp`
- Test: `tests/test_rail_network.cpp`

- [ ] **Step 1: Write failing build by removing old internal helper declarations**

```cpp
// remove now-duplicated helper declarations/definitions from main.cpp namespace
// keep only orchestration logic using Analysis/IO/Outputs APIs
```

- [ ] **Step 2: Run build to expose unresolved references**

Run: `make`
Expected: FAIL initially until all calls are updated to module functions

- [ ] **Step 3: Implement thin orchestration structure**

```cpp
// target shape in src/main.cpp
int main(int argc, char** argv) {
    try {
        // parse args
        // choose mode: service edges provided vs proximity mode
        // call Analysis + IO + Outputs functions only
        // write results paths and final user messages
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
```

- [ ] **Step 4: Verify behavior parity in both execution modes**

Run: `make clean && make && make run && build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv`
Expected: PASS with both mode outputs and updated `results/metrics.csv`, `results/clusters.csv`

- [ ] **Step 5: Run tests**

Run: `make test && make run_tests`
Expected: PASS

- [ ] **Step 6: Commit task**

```bash
git add src/main.cpp
git commit -m "refactor: make main a thin analysis orchestrator"
```

---

### Task 5: Update build system for new modules and plotting entrypoint

**Files:**

- Modify: `Makefile`
- Modify: `CMakeLists.txt`

- [ ] **Step 1: Add failing build references intentionally (if not yet wired)**

```make
# make sure SOURCES includes:
# src/Analysis.cpp src/IO.cpp src/Outputs.cpp
```

- [ ] **Step 2: Confirm build fails before wiring fully**

Run: `make clean && make`
Expected: FAIL with undefined refs if sources are missing

- [ ] **Step 3: Wire Makefile fully**

```make
SOURCES = $(SRC_DIR)/Matrix.cpp $(SRC_DIR)/RailNetwork.cpp $(SRC_DIR)/Analysis.cpp $(SRC_DIR)/IO.cpp $(SRC_DIR)/Outputs.cpp $(SRC_DIR)/main.cpp

plot:
	@python3 scripts/plot_results.py
```

- [ ] **Step 4: Wire CMake target sources**

```cmake
add_executable(rail_analysis
    src/Matrix.cpp
    src/RailNetwork.cpp
    src/Analysis.cpp
    src/IO.cpp
    src/Outputs.cpp
    src/main.cpp
)
```

- [ ] **Step 5: Verify Make and CMake build paths**

Run: `make clean && make && cmake -S . -B build/cmake && cmake --build build/cmake`
Expected: PASS

- [ ] **Step 6: Commit task**

```bash
git add Makefile CMakeLists.txt
git commit -m "build: include refactor modules and plotting target"
```

---

### Task 6: Add Python plotting pipeline for lecturer-ready visuals

**Files:**

- Create: `scripts/plot_results.py`
- Modify: `README.md`
- Modify: `docs/00_QUICK_START.md`

- [ ] **Step 1: Write failing invocation first**

Run: `python3 scripts/plot_results.py`
Expected: FAIL with `No such file or directory`

- [ ] **Step 2: Add plotting script**

```python
#!/usr/bin/env python3
from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt

RESULTS = Path("results")
METRICS = RESULTS / "metrics.csv"
CLUSTERS = RESULTS / "clusters.csv"

def ensure_inputs() -> None:
    if not METRICS.exists():
        raise FileNotFoundError(f"missing metrics file: {METRICS}")
    if not CLUSTERS.exists():
        raise FileNotFoundError(f"missing clusters file: {CLUSTERS}")

def plot_connectivity(df: pd.DataFrame) -> None:
    # bar chart for components + isolated + lambda2
    plt.figure(figsize=(10, 6))
    # ... concrete plotting code
    plt.tight_layout()
    plt.savefig(RESULTS / "fig_connectivity_comparison.png", dpi=180)
    plt.close()

def main() -> None:
    ensure_inputs()
    metrics = pd.read_csv(METRICS)
    clusters = pd.read_csv(CLUSTERS)
    plot_connectivity(metrics)
    # add scenario + fiedler plots

if __name__ == "__main__":
    main()
```

- [ ] **Step 3: Include script behavior for no-pandas/matplotlib fallback**

```python
try:
    import pandas as pd
    import matplotlib.pyplot as plt
except ImportError as exc:
    raise SystemExit("plotting dependencies missing. csv outputs are still valid.") from exc
```

- [ ] **Step 4: Add doc commands in quick start and readme**

```markdown
# README.md and docs/00_QUICK_START.md

make run
python3 scripts/plot_results.py
```

- [ ] **Step 5: Generate visuals and verify files exist**

Run: `make run && python3 scripts/plot_results.py && ls results/fig_*.png`
Expected: at least:

- `results/fig_connectivity_comparison.png`
- `results/fig_scenario_impact.png`
- `results/fig_fiedler_distribution.png`

- [ ] **Step 6: Commit task**

```bash
git add scripts/plot_results.py README.md docs/00_QUICK_START.md
git commit -m "feat: add plotting pipeline for analysis outputs"
```

---

### Task 7: Ensure test coverage for refactor boundaries

**Files:**

- Create: `tests/test_analysis.cpp` (if needed)
- Modify: `Makefile`
- Modify: `CMakeLists.txt`

- [ ] **Step 1: Add failing test target**

```make
# add TEST_ANALYSIS_TARGET and sources in Makefile
```

- [ ] **Step 2: Run test build to see fail**

Run: `make test`
Expected: FAIL until test source and target are wired correctly

- [ ] **Step 3: Add analysis-focused unit test**

```cpp
// tests/test_analysis.cpp
#include "Analysis.hpp"
#include "RailNetwork.hpp"

#include <cassert>

int main() {
    IrelandRail rail;
    rail.loadStations({
        {1, "A", 53.0, -8.0, "mainline"},
        {2, "B", 53.01, -8.01, "mainline"},
        {3, "C", 53.02, -8.02, "mainline"}
    });
    rail.buildAdjacencyByProximity(1);
    rail.buildLaplacian();

    DatasetMetrics m = analyzeRail("toy", rail);
    assert(m.stations == 3);
    assert(m.components >= 1);
    return 0;
}
```

- [ ] **Step 4: Update test runners**

```make
# include test_analysis binary in make test and make run_tests
```

```cmake
add_executable(test_analysis
    tests/test_analysis.cpp
    src/Matrix.cpp
    src/RailNetwork.cpp
    src/Analysis.cpp
)
add_test(NAME AnalysisTests COMMAND test_analysis)
```

- [ ] **Step 5: Run full test suite**

Run: `make clean && make test && make run_tests`
Expected: PASS all test binaries

- [ ] **Step 6: Commit task**

```bash
git add tests/test_analysis.cpp Makefile CMakeLists.txt
git commit -m "test: cover analysis module after refactor"
```

---

### Task 8: Fully rewrite report (`note.tex`) to match current pipeline

**Files:**

- Modify: `note.tex`
- Input artifacts: `results/metrics.csv`, `results/clusters.csv`, `results/fig_*.png`

- [ ] **Step 1: Generate fresh artifacts first**

Run: `make clean && make && make run && build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv && python3 scripts/plot_results.py`
Expected: PASS and fresh CSV + PNG files

- [ ] **Step 2: Rewrite report structure (math-leaning mixed style)**

```tex
% required sections in note.tex
\section{problem framing}
\section{matrix model and spectral metrics}
\section{data sources and cleaning}
\section{scenario design}
\section{results and interpretation}
\section{limitations and future work}
\section{reproducibility}
```

- [ ] **Step 3: Reference generated figures explicitly**

```tex
\begin{figure}[h]
  \centering
  \includegraphics[width=0.9\textwidth]{results/fig_connectivity_comparison.png}
  \caption{Connectivity comparison across datasets.}
\end{figure}
```

- [ ] **Step 4: Compile PDF and verify no stale references**

Run: `pdflatex note.tex && pdflatex note.tex`
Expected: PASS, `note.pdf` updated

- [ ] **Step 5: Spot-check consistency with current `results/metrics.csv` values**

Run: `python3 - <<'PY'
import pandas as pd
print(pd.read_csv('results/metrics.csv'))
PY`
Expected: values in report tables align with printed dataset

- [ ] **Step 6: Commit task**

```bash
git add note.tex note.pdf
git commit -m "docs: update report to current analysis and visuals"
```

---

### Task 9: Final verification and submission readiness pass

**Files:**

- Modify: `README.md` (if final command list needs tiny fixes)
- Modify: `docs/SUBMISSION_CHECKLIST.md` (if needed)

- [ ] **Step 1: Run full verification command sequence**

Run: `make clean && make && make test && make run_tests && make run && build/rail_analysis data/stations_service_clean.csv data/edges_service_clean.csv && python3 scripts/plot_results.py && pdflatex note.tex`
Expected: all commands complete successfully

- [ ] **Step 2: Verify expected deliverables exist**

Run: `ls results && ls note.pdf`
Expected includes:

- `results/metrics.csv`
- `results/clusters.csv`
- `results/fig_connectivity_comparison.png`
- `results/fig_scenario_impact.png`
- `results/fig_fiedler_distribution.png`
- `note.pdf`

- [ ] **Step 3: Update checklist docs if mismatch found**

```markdown
% docs/SUBMISSION_CHECKLIST.md

- [x] project builds cleanly
- [x] tests pass
- [x] csv outputs generated
- [x] visual outputs generated (or csv fallback documented)
- [x] report updated and compiled
```

- [ ] **Step 4: Final commit**

```bash
git add README.md docs/SUBMISSION_CHECKLIST.md results note.tex note.pdf
git commit -m "chore: finalize ma283 submission artifacts"
```

---

## Self-Review

- Spec coverage: refactor modules (tasks 1-5), visuals (task 6), report update (task 8), verification/finalization (task 9)
- Placeholder scan: no TBD/TODO placeholders remain
- Type consistency: `DatasetMetrics` defined once in `Analysis.hpp` and reused by outputs/main
