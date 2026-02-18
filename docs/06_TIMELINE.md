# 8-Week Implementation Timeline

Detailed week-by-week plan with deliverables and milestones.

---

## Week 1: Setup & Matrix Class Foundation

**Goal:** Get the Matrix class compiling and tested

### Tasks

- [ ] Initialize Git repo with clean structure
- [ ] Create directory layout (src/, include/, tests/, data/)
- [ ] Write Matrix.hpp interface
- [ ] Implement basic operations (constructor, get, set)
- [ ] Implement matrix arithmetic (add, subtract, multiply)
- [ ] Implement transpose
- [ ] Write test_matrix.cpp
- [ ] Verify compilation with Makefile

### Deliverables

- ✅ `include/Matrix.hpp` (complete header, ~150 lines)
- ✅ `src/Matrix.cpp` (basic operations, ~200 lines)
- ✅ `tests/test_matrix.cpp` (basic tests)
- ✅ `Makefile` or `CMakeLists.txt`
- ✅ Git repo with initial commit

### Milestones

```bash
make test
./build/test_matrix
# Output: All arithmetic operations pass ✓
```

### Time Estimate

- Matrix class: 3-4 hours
- Tests: 1-2 hours
- Makefile: 0.5-1 hour

---

## Week 2: Eigenvalue Algorithms

**Goal:** Implement core linear algebra algorithms

### Tasks

- [ ] Implement Gaussian elimination (rank)
- [ ] Test rank() on known matrices (rank-deficient, full rank)
- [ ] Implement power iteration (largest eigenvalue)
- [ ] Test eigenvalue convergence
- [ ] Implement largestEigenvector()
- [ ] Add Vector helper class
- [ ] Integration tests: Matrix·Vector operations

### Deliverables

- ✅ `Matrix::rank()` - Gaussian elimination with pivoting
- ✅ `Matrix::largestEigenvalue()` - Power iteration
- ✅ `Matrix::largestEigenvector()` - Eigenvector computation
- ✅ `Vector` helper class
- ✅ Extended test suite

### Tests to Pass

```bash
# Test 1: Rank of rank-deficient matrix
Matrix B(3, 3);  // Two rows are identical
assert(B.rank() == 1);

# Test 2: Rank of full-rank matrix
Matrix A(3, 3);  // No linear dependence
assert(A.rank() == 3);

# Test 3: Eigenvalue convergence
double lambda = A.largestEigenvalue();
// Compare with known value

# Test 4: Simple network
Matrix adj(3, 3);
// Build 3-node connected network
assert(adj.largestEigenvalue() > 0);
```

### Milestones

```bash
# Power iteration should converge in < 30 iterations
# Eigenvalues should match analytical solutions for 2×2, 3×3 matrices
```

### Time Estimate

- Gaussian elimination: 2-3 hours (tricky with pivoting)
- Power iteration: 1-2 hours
- Testing: 1-2 hours

---

## Week 3: Data Acquisition & Network Loading

**Goal:** Get real Irish rail data into program

### Tasks

- [ ] Query Overpass API for Ireland rail stations
- [ ] Query Overpass API for rail tracks (ways)
- [ ] Parse JSON/CSV into stations.csv format
- [ ] Extract edges from tracks, create edges.csv
- [ ] Validate data (station counts, edge counts)
- [ ] Write RailNetwork.hpp (interface)
- [ ] Implement loadStationsFromCSV()
- [ ] Implement loadEdgesFromCSV()

### Deliverables

- ✅ `data/stations.csv` (120 rows, columns: id, name, lat, lon, service_type)
- ✅ `data/edges.csv` (150 rows, columns: src, dst, distance)
- ✅ `include/RailNetwork.hpp` (class interface)
- ✅ `src/RailNetwork.cpp` (initial implementation, ~100 lines)
- ✅ `data/README.txt` (data format documentation)

### Data Format Validation

```bash
# stations.csv
wc -l data/stations.csv  # Should be ~120 rows (+ header)
head data/stations.csv   # Check format

# edges.csv
wc -l data/edges.csv     # Should be ~150 rows (+ header)
head data/edges.csv      # Check format

# Cross-check against data.gov.ie TOA21
# Station count should match official statistics
```

### Milestones

```bash
# Program should successfully load data
IrelandRail ireland;
ireland.loadStationsFromCSV("data/stations.csv");
ireland.loadEdgesFromCSV("data/edges.csv");
std::cout << "Loaded " << ireland.getNetworkSize() << " stations\n";
// Output: "Loaded 120 stations"
```

### Time Estimate

- API queries: 1-2 hours
- Data parsing/conversion: 2-3 hours
- Validation: 1 hour

### Important Notes

- Use https://overpass-turbo.eu/ for visual query building
- Export as CSV/GeoJSON format
- Test with smaller subsets first (Dublin area)
- Keep raw data in `data/ireland_rail_raw.csv` for reference

---

## Week 4: Build & Compute Matrices

**Goal:** Construct adjacency, degree, Laplacian matrices; run spectral analysis

### Tasks

- [ ] Implement buildAdjacencyMatrix()
- [ ] Implement buildLaplacian()
- [ ] Implement buildDegreeMatrix()
- [ ] Compute spectral metrics:
  - [ ] rank(Laplacian)
  - [ ] largest eigenvalue
  - [ ] Verify rank = 119 for connectivity
- [ ] Write computeSpectralMetrics() function
- [ ] Integration test: full pipeline from CSV to results

### Deliverables

- ✅ Completed `RailNetwork.cpp` (~200 lines)
- ✅ Function: `buildAdjacencyMatrix()` - populates A from edges
- ✅ Function: `buildLaplacian()` - creates L = D - A
- ✅ Function: `computeSpectralMetrics()` - main analysis
- ✅ Test output file `results/metrics_initial.txt`

### Key Computations

```cpp
// What we compute:
int rank_L = laplacian.rank();
double lambda1 = adjacency.largestEigenvalue();
vector<double> eigenvector = adjacency.largestEigenvector();

// What we expect:
// rank_L == 119 (network is connected)
// lambda1 > 0 (typical value: 40-50)
// eigenvector[Dublin] > eigenvector[rural_station]
```

### Milestones

```
✓ Load 120 stations from CSV
✓ Build 120×120 adjacency matrix
✓ Build 120×120 Laplacian matrix
✓ Compute rank(L) = 119 → CONNECTED ✓
✓ Compute λ₁(A) = 42.156
✓ Compute eigenvector
```

### Time Estimate

- Matrix construction: 1-2 hours
- Spectral computation: 1 hour
- Testing: 1-2 hours

---

## Week 5: Centrality & Failure Analysis

**Goal:** Compute eigenvector centrality and failure impact analysis

### Tasks

- [ ] Normalize eigenvector for centrality
- [ ] Rank stations by centrality (top 50)
- [ ] Implement analyzeEigenvectorCentrality()
- [ ] Implement analyzeFailureScenarios()
  - For each station i:
    - Remove station i
    - Recompute rank(L_without_i)
    - Track Δrank
- [ ] Export centrality rankings to CSV
- [ ] Export failure analysis to CSV

### Deliverables

- ✅ `results/centrality_rankings.csv`
  - Columns: rank, station_name, centrality_score
  - Sorted by centrality (descending)
  
- ✅ `results/failure_analysis.csv`
  - Columns: station, centrality, delta_rank, criticality
  - Sorted by Δrank (descending)

### Expected Results

```
Centrality Rankings (top 10):
1. Dublin Heuston:     1.00
2. Cork Kent:          0.94
3. Dublin Connolly:    0.92
4. Dublin Pearse:      0.90
5. Galway Ceannt:      0.81
...

Failure Analysis (most critical):
1. Dublin Heuston:    Δrank=1 CRITICAL
2. Cork Kent:         Δrank=1 CRITICAL
3. Dublin Connolly:   Δrank=1 CRITICAL
...
```

### Milestones

```
✓ Top 10 stations identified (Dublin/Cork/Galway hubs)
✓ Critical bottlenecks identified
✓ Results exported to CSV format
```

### Time Estimate

- Centrality computation: 1-2 hours
- Failure analysis (O(n) iterations of rank): 2-3 hours (slowest part!)
- Export/formatting: 1 hour

### Note

Failure analysis is the most computationally expensive: O(n²) with n=120 iterations of O(n³) rank computation = O(n⁴) worst case. May take 10-30 seconds.

---

## Week 6: Visualization & Initial Report

**Goal:** Create visualizations and draft report content

### Tasks

- [ ] Generate network graph visualization
  - [ ] Node positions (spring layout or spectral layout)
  - [ ] Node colors by centrality
  - [ ] Edge weights/widths
  - Export to PNG/SVG

- [ ] Generate eigenvalue spectrum plot
  - [ ] Bar chart: λ₁, λ₂, ..., λₙ
  - [ ] Highlight λ₂ (algebraic connectivity)

- [ ] Generate failure heatmap
  - [ ] Heatmap: station removal vs Δrank
  - [ ] Color intensity = impact severity

- [ ] Write report sections 1-3:
  - [ ] 1. Introduction (1 page)
  - [ ] 2. Mathematical Framework (2-3 pages)
  - [ ] 3. Methods (1-2 pages)

### Deliverables

- ✅ `results/network_graph.png` (network visualization)
- ✅ `results/eigenvalue_spectrum.png` (λ plot)
- ✅ `results/failure_heatmap.png` (removal impact)
- ✅ `report/draft_sections_1-3.txt` (report sections)

### Visualization Tools

```python
# Python script for visualization (you'll write this)
import matplotlib.pyplot as plt
import networkx as nx

# Load results from your C++ analysis
# Plot and save
```

Or use gnuplot/etc.

### Milestones

```
✓ Network graph shows Dublin hub prominently
✓ Eigenvalue plot shows decay pattern
✓ Failure heatmap shows Dublin as critical
✓ Report draft has mathematical rigor
```

### Time Estimate

- Visualization code: 2-3 hours
- Report writing sections 1-3: 2-3 hours

---

## Week 7: Complete Report & Polish

**Goal:** Finish report, complete all analysis sections

### Tasks

- [ ] Write report sections 4-7:
  - [ ] 4. Results (2-3 pages) + embedded figures
  - [ ] 5. Interpretation (1-2 pages)
  - [ ] 6. Connection to Rachel's Research (0.5-1 page)
  - [ ] 7. Conclusion (0.5 page)

- [ ] Assemble complete PDF report
- [ ] Create GitHub repo
- [ ] Write clean README.md for repo
- [ ] Add code comments and docstrings
- [ ] Verify reproducibility (can someone else run it?)
- [ ] Proofread report
- [ ] Create data documentation

### Deliverables

- ✅ `report/ireland_rail_spectral_analysis.pdf` (8-12 pages, complete)
- ✅ GitHub repo with:
  - ✅ All source code
  - ✅ Makefile
  - ✅ Data files
  - ✅ README with build/run instructions
  - ✅ Results directory
  - ✅ Clean commit history

### Report Checklist

- [ ] Introduction: Motivates project, states goals
- [ ] Mathematics: Clear definitions, justified choices
- [ ] Methods: Explains algorithms and implementation
- [ ] Results: Presents metrics with interpretation
- [ ] Interpretation: Explains what results mean
- [ ] Rachel connection: Ties to her research
- [ ] Conclusion: Summarizes findings and suggests next steps
- [ ] All figures embedded with captions
- [ ] Proper citations and references

### Milestones

```
✓ Report is 8-12 pages
✓ All figures embedded
✓ PDF looks professional
✓ GitHub repo is public and well-documented
✓ Code compiles and runs from scratch
```

### Time Estimate

- Report writing: 3-4 hours
- GitHub setup: 1 hour
- Code cleanup/docs: 1-2 hours
- Proofreading: 1 hour

---

## Week 8: Final Submission & Extensions

**Goal:** Final touches, submit, and explore extensions

### Tasks

- [ ] Final PDF review and formatting
- [ ] Test build/run on clean checkout from GitHub
- [ ] Create tar archive of project
- [ ] Email Rachel with GitHub link (optional)
- [ ] Upload to Canvas
- [ ] Extension work (optional):
  - [ ] Weighted edges (travel time)
  - [ ] Community detection (Fiedler vector)
  - [ ] Rewrite in Rust
  - [ ] Interactive visualization (D3.js)

### Deliverables

- ✅ Final PDF report uploaded to Canvas
- ✅ GitHub repo link shared
- ✅ All project files archived
- ✅ Optional extensions (if time)

### Submission Checklist

- [ ] PDF report uploaded
- [ ] All team members upload same file
- [ ] Contribution statement included (if group work)
- [ ] GitHub repo link in submission comments
- [ ] Email optional but recommended
- [ ] Keep backup copy locally

### Milestones

```
✓ Submission is complete
✓ Report is professional and clear
✓ Code is reproducible
✓ Ready for Rachel's evaluation
```

### Time Estimate

- Final review: 1-2 hours
- Testing: 1 hour
- Extensions: 2-4 hours (optional)

---

## Sync with Course Calendar

| Week | Course Event | Your Milestone |
|------|-------------|-----------------|
| 1 | Lectures 1-2 | Matrix class tests pass |
| 2 | Lectures 3-5 (Gaussian elim) | Gaussian elimination works |
| 3 | Lectures 6-7 | Real data loaded |
| 4 | Lecture 11 (Rank) | rank(L) = 119 verified |
| 5 | Lectures 12-14 (Eigenvalues) | Centrality + failure analysis |
| 6 | Midterm test prep | Report draft 50% done |
| 7 | Final exam prep | Report complete |
| 8 | Exam period | Project submitted |

---

## Total Time Budget

| Phase | Time |
|-------|------|
| Week 1-2 (Algorithms) | 10-15 hours |
| Week 3-4 (Data + Matrices) | 8-10 hours |
| Week 5 (Analysis) | 4-6 hours |
| Week 6 (Visualization) | 4-6 hours |
| Week 7 (Report) | 6-8 hours |
| Week 8 (Polish + Submit) | 2-4 hours |
| **TOTAL** | **34-49 hours** |

**Average: 4-6 hours per week**

---

## Risk Mitigation

### If behind schedule:

- **Week 1-2:** Skip unit tests temporarily, add later
- **Week 3-4:** Use simplified data (Dublin only) first
- **Week 5-6:** Focus on top 10 centrality rankings, skip detailed failure analysis
- **Week 7:** Prioritize results section, basic conclusion
- **Week 8:** Submit what you have, note missing components

### If ahead of schedule:

- Add weighted graph analysis (travel time weights)
- Implement spectral clustering (Fiedler vector)
- Add interactive web visualization
- Rewrite performance-critical parts in Rust
- Analyze multiple scenarios (current vs. proposed upgrades)

---

## Success Criteria

By end of project, you should have:

- ✅ Working C++ program that loads Irish rail network
- ✅ Eigenvalue computation on real 120×120 matrix
- ✅ Rank verification: rank(L) = 119
- ✅ Top stations identified by centrality
- ✅ Critical infrastructure points identified
- ✅ Professional report (8-12 pages)
- ✅ Clean GitHub repository
- ✅ All results reproducible

---

**You've got this. Stick to the timeline, commit regularly, and you'll be done in 8 weeks with a 9-10 project.**
