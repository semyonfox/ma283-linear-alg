# MA283: Spectral Analysis of Ireland's Rail Network

**Student Project for Dr. Rachel Quinlan's Linear Algebra (MA283) Course**  
**University of Galway | Semester 2 (Jan-Apr 2026)**  
Full network analysis using spectral graph theory and computational linear algebra.

---

## Table of Contents

1. [Project Overview](#project-overview)
2. [Learning Outcomes Alignment](#learning-outcomes-alignment)
3. [Mathematical Framework](#mathematical-framework)
4. [Data Sources & APIs](#data-sources--apis)
5. [Language Recommendation](#language-recommendation)
6. [Implementation Plan](#implementation-plan)
7. [Assessment Criteria](#assessment-criteria)
8. [Timeline](#timeline)

---

## Project Overview

### Goal

Analyze Ireland's complete rail network (120+ stations, 150+ connections) using spectral graph theory and linear algebra to:

- Compute network eigenvalues and eigenvectors
- Identify critical stations via eigenvector centrality
- Quantify network resilience (algebraic connectivity)
- Prove combinatorial rank properties specific to Irish rail topology
- Provide actionable insights for infrastructure planning

### Context

- **Network:** 84 mainline stations + 36 DART commuter stations = 120 total
- **Current event:** Galway Ceannt expansion (2→5 platforms, Q4 2026)
- **Athenry-Galway:** Single-track with passing loops; proposed double-tracking
- **Alignment:** Your analysis quantifies capacity gains via eigenvalue changes

### Key Advantage

This project is **specifically designed around Dr. Rachel Quinlan's research expertise** in:
- Combinatorial matrix rank properties
- Entry pattern matrices
- Linear transformations applied to networks

From her published work: _"Maximum rank of completions of entry pattern matrices"_ and spectral properties of graph Laplacians.

---

## Learning Outcomes Alignment

### Directly Uses MA283 Lecture Content

| Lecture | Topic | Application | Status |
|---------|-------|-------------|--------|
| **7** | Linear Transformations | Rail network as linear map T: ℝⁿ → ℝⁿ | ✓ Core |
| **11** | Rank | Network connectivity; rank(L) = \|V\|-1 for connected graphs | ✓ Core |
| **13** | Change of Basis | Alternative representations (eigenbasis) | ✓ Core |
| **14** | Eigenvectors | **Central to spectral analysis** | ✓ Core |
| **4** | Solutions of Linear Systems | Solving (L - λI)v = 0 for eigenvalues | ✓ Supporting |
| **3** | Gauss-Jordan Elimination | Computing row echelon form for rank | ✓ Supporting |

### Chapter References

- **Chapter 3:** Linear transformations, eigenvectors and similarity  
  → Spectral decomposition A = PDP⁻¹
  
- **Chapter 4:** Inner products, orthogonality and projections  
  → Orthogonal eigenvectors for symmetric matrices

### Beyond MA283 (Optional Advanced)

- Laplacian matrix: L = D - A
- Algebraic connectivity: λ₂(L) (2nd smallest eigenvalue)
- Fiedler vector: Eigenvector for network bipartitioning
- Cheeger inequality: Relation between eigenvalues and graph expansion

---

## Mathematical Framework

### 1. Network Representation

**Adjacency Matrix** A: n × n where n = # stations
```
A[i,j] = 1 if direct rail connection between station i and j
A[i,j] = 0 otherwise
A is symmetric (undirected network)
A is sparse (typical: 150 edges in 120×120 = 1.25% fill rate)
```

**Degree Matrix** D: diagonal matrix
```
D[i,i] = sum of row i in A (number of connections at station i)
D[i,j] = 0 for i ≠ j
```

**Laplacian Matrix** L: graph Laplacian
```
L = D - A
Symmetric, positive semi-definite
Eigenvalues: 0 = λ₁ ≤ λ₂ ≤ ... ≤ λₙ
```

### 2. Key Spectral Metrics

| Metric | Definition | Rail Interpretation | Computation |
|--------|-----------|-------------------|-------------|
| **Adjacency λ₁** | Largest eigenvalue of A | Network "expansion capacity" | Power iteration |
| **Algebraic Connectivity** | λ₂(L) = 2nd smallest Laplacian eigenvalue | Network robustness; >0 iff connected | Sparse eigenvalue solver |
| **Spectral Gap** | λ₁(A) - λ₂(A) | Well-connectedness; larger = better mixing | |
| **Eigenvector Centrality** | v_{i,1} (component of largest eigenvector) | Importance of station i | Normalized eigenvector |
| **Network Diameter** | max shortest path length | Longest journey between stations | BFS from each node |
| **Rank** | rank(L) = n-1 iff connected; <n-1 iff disconnected | Connectivity status | Gaussian elimination |

### 3. Rachel's Specialty: Pattern Matrices

**Entry Pattern Matrix** P: 0/1 matrix indicating which positions can be non-zero

Example (Athenry-Oranmore-Galway subset):
```
     Athenry  Oranmore  Galway
     --------  --------  ------
Athenry [  0      1       0   ]  ← No direct Athenry-Galway track
Oranmore[  1      0       1   ]  ← All connections through Oranmore
Galway  [  0      1       0   ]
```

**Theorem (Quinlan's Research):**  
Any adjacency matrix A respecting this pattern P has rank(A) ≤ 2.

**Proof:** Row₁ + Row₃ = 2 × Row₂ (linear dependence)

**Your Project Extension:**  
Compare rank properties of current vs. double-tracked configuration.

---

## Data Sources & APIs

### SOURCE 1: OpenRailwayMap (RECOMMENDED)

**Why:** Complete, authoritative, GeoJSON-ready network topology

**Access:**
- **Visual Builder:** https://overpass-turbo.eu/
- **API Endpoint:** https://overpass-api.de/api/interpreter
- **Query Language:** Overpass QL (SQL-like for OSM data)

**Sample Query (Ireland rail network):**
```overpass
[bbox:51.3,-10.5,55.5,-5.3];  // Ireland bounding box
(
  node["railway"="station"](bbox);
  way["railway"~"rail|light_rail|tram"](bbox);
);
out center;
```

**Outputs:**
- Station names, coordinates (lat/lon), IDs
- Track segments with endpoints
- Infrastructure (signals, switches)
- Service types (DART, Intercity, Commuter)

**Rate Limit:** ~1000 requests/86400 seconds (generous)

**Python Implementation:**
```python
import requests
import json

query = """
[bbox:51.3,-10.5,55.5,-5.3];
node["railway"="station"](bbox);
out center json;
"""

response = requests.post(
    'https://overpass-api.de/api/interpreter',
    data=query
)
stations = json.loads(response.text)
```

### SOURCE 2: Irish Government Data (data.gov.ie)

**Dataset:** TOA21 - Rail Infrastructure

**Access:** https://ws.cso.ie/public/api.restful/PxStat.Data.Cube_API.ReadDataset/TOA21/CSV/1.0/en

**Content:**
- Official rail statistics (2007-present)
- Track lengths, gauge info
- Passenger journeys by route
- Validation for network structure

**Use Case:** Cross-check station counts and service types

### SOURCE 3: Wikipedia API (Supplementary)

**Access:** https://en.wikipedia.org/w/api.php

**Content:**
- Irish railway station list with service types
- Historical information
- Station descriptions

**Python:**
```python
import requests

url = "https://en.wikipedia.org/w/api.php"
params = {
    'action': 'query',
    'list': 'search',
    'srsearch': 'Irish railway stations',
    'format': 'json'
}

r = requests.get(url, params=params)
results = r.json()
```

### SOURCE 4: OpenStreetMap Nominatim (Geocoding)

**Purpose:** Validate coordinates from Overpass

**Access:** https://nominatim.openstreetmap.org/

**Use:** Cross-reference station lat/lon with official sources

### Integration Strategy

```
Overpass API (get topology + coords)
        ↓
Wikipedia (validate station names + types)
        ↓
data.gov.ie (check statistics)
        ↓
Build Adjacency Matrix
        ↓
Spectral Analysis
```

---

## Language Recommendation

### VERDICT: **PYTHON (with Rust optional)**

#### Why Python First

1. **Perfect for academic context**
   - Standard in research/scientific computing
   - Rachel likely expects NumPy/SciPy (implicit in teaching context)

2. **Exact libraries for this task**
   ```python
   numpy          # Matrix operations, eigenvalues (np.linalg.eig)
   scipy.sparse   # Sparse matrices (rail network is sparse)
   scipy.linalg   # Advanced eigenvalue solvers (eigsh for symmetric)
   networkx       # Graph algorithms, centrality measures
   pandas         # Data cleaning from APIs
   matplotlib     # Visualization
   requests       # API calls
   ```

3. **Rapid iteration**
   - Prototype in hours, not days
   - Easy to explain code to Rachel
   - No compilation, run directly

4. **Production-quality output**
   - Exact reproducibility
   - Clear, readable code
   - Perfect for academic report

#### Sample Python Workflow

```python
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.linalg import eigsh
import networkx as nx
import pandas as pd

# 1. Load network from Overpass API
stations = load_from_overpass()  # Returns DataFrame
edges = extract_edges(stations)

# 2. Build adjacency matrix
n = len(stations)
A = np.zeros((n, n))
for src, dst in edges:
    A[src, dst] = 1
    A[dst, src] = 1

# 3. Compute eigenvalues
eigenvalues = np.linalg.eigvals(A)
eigenvalues = np.sort(eigenvalues)[::-1]
print(f"Largest eigenvalue λ₁ = {eigenvalues[0]:.4f}")

# 4. Laplacian eigenvalues (algebraic connectivity)
degree = np.diag(np.sum(A, axis=1))
L = degree - A
lap_eigs = np.linalg.eigvals(L)
print(f"Algebraic connectivity λ₂(L) = {sorted(lap_eigs)[1]:.6f}")

# 5. Eigenvector centrality
G = nx.from_numpy_array(A)
centrality = nx.eigenvector_centrality(G)
top_stations = sorted(centrality.items(), key=lambda x: x[1], reverse=True)[:5]

# 6. Export results
import json
results = {
    'largest_eigenvalue': eigenvalues[0],
    'algebraic_connectivity': sorted(lap_eigs)[1],
    'top_5_central_stations': [stations.loc[i, 'name'] for i, _ in top_stations]
}
with open('results.json', 'w') as f:
    json.dump(results, f, indent=2)
```

#### When Rust is Useful (Optional)

**Use Rust if:**
- You want to build a **reusable spectral analysis tool**
- You need **high-performance eigenvalue computation**
- You want to show **advanced systems programming knowledge**

**Rust libraries:**
```rust
ndarray          // NumPy-equivalent matrix library
ndarray-linalg   // Eigenvalue solvers (via LAPACK)
petgraph         // Graph algorithms
reqwest          // HTTP requests to APIs
csv              // CSV parsing
```

**Note:** Rust is **overkill for this project** unless you want the extra challenge. Python lets you focus on math/interpretation.

#### C++: NOT RECOMMENDED

**Why C++ is not ideal:**
- Memory management overhead (use Eigen library, but adds complexity)
- Slower prototyping (compilation times)
- Not standard for this type of academic work
- Boilerplate code obscures mathematical elegance
- Rachel won't expect it (scientific code = Python in academia)

**Only use C++ if:**
- You've already learned it deeply
- You want to optimize a specific algorithm from scratch
- You're building a production system (not a course project)

---

## Implementation Plan

### Phase 1: Data Acquisition & Cleaning (Week 1-2)

**Objective:** Build clean, validated adjacency matrix

**Steps:**

1. Query Overpass API for Irish rail stations + tracks
2. Extract GeoJSON format
3. Clean data: handle duplicates, validate coordinates
4. Cross-check counts against data.gov.ie
5. Build station ID mapping (lat/lon → matrix index)
6. Export as `stations.csv` and `edges.csv`

**Deliverables:**
```
data/
├── stations.csv      # id, name, lat, lon, service_type
├── edges.csv         # src_id, dst_id, distance_km, travel_time_min
├── adjacency.npy     # n×n binary matrix
└── validation.txt    # Statistics + cross-checks
```

**Python Skeleton:**
```python
# scripts/1_data_acquisition.py
import requests, json, pandas as pd, numpy as np

def query_overpass():
    """Fetch Irish rail network from Overpass API"""
    pass

def validate_data():
    """Cross-check against data.gov.ie"""
    pass

def build_adjacency_matrix():
    """Create n×n sparse matrix"""
    pass

if __name__ == '__main__':
    stations_df = query_overpass()
    stations_df = validate_data(stations_df)
    A = build_adjacency_matrix(stations_df)
    np.save('data/adjacency.npy', A)
    print(f"Network: {A.shape[0]} stations, {A.sum()/2} connections")
```

### Phase 2: Eigenvalue Computation (Week 3)

**Objective:** Compute spectral metrics

**Steps:**

1. Load adjacency matrix A
2. Compute eigenvalues of A (all n values)
3. Compute eigenvalues of Laplacian L = D - A
4. Extract largest eigenvalue, spectral gap, algebraic connectivity
5. Compute eigenvectors (for centrality)
6. Handle numerical precision (1e-10 threshold for zero eigenvalues)

**Deliverables:**
```
results/
├── eigenvalues.json        # λ₁, λ₂, ..., λₙ
├── laplacian_eigenvalues.json
├── algebraic_connectivity.txt
└── spectral_metrics.txt
```

**Python Skeleton:**
```python
# scripts/2_spectral_analysis.py
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.linalg import eigsh
import json

def compute_adjacency_eigenvalues(A):
    """Full spectrum (dense if n < 200)"""
    eigs = np.linalg.eigvals(A)
    return np.sort(eigs)[::-1]

def compute_laplacian_eigenvalues(A):
    """Laplacian L = D - A; focus on smallest non-zero"""
    degree = np.diag(np.sum(A, axis=1))
    L = degree - A
    if A.shape[0] < 200:
        eigs = np.linalg.eigvals(L)
    else:
        eigs = eigsh(csr_matrix(L), k=10, which='SA')
    return np.sort(eigs)

def algebraic_connectivity(A):
    """λ₂(L) = smallest non-zero Laplacian eigenvalue"""
    eigs = compute_laplacian_eigenvalues(A)
    non_zero = eigs[eigs > 1e-10]
    return non_zero[0] if len(non_zero) > 0 else 0

if __name__ == '__main__':
    A = np.load('data/adjacency.npy')
    
    # Adjacency spectrum
    adj_eigs = compute_adjacency_eigenvalues(A)
    
    # Laplacian spectrum
    lap_eigs = compute_laplacian_eigenvalues(A)
    
    # Key metrics
    metrics = {
        'largest_eigenvalue': float(adj_eigs[0]),
        'spectral_gap': float(adj_eigs[0] - adj_eigs[1]),
        'algebraic_connectivity': float(algebraic_connectivity(A)),
        'network_diameter': compute_diameter(A)
    }
    
    with open('results/spectral_metrics.json', 'w') as f:
        json.dump(metrics, f, indent=2)
```

### Phase 3: Network Analysis & Centrality (Week 4)

**Objective:** Identify critical stations and network structure

**Steps:**

1. Compute eigenvector centrality (using largest eigenvector)
2. Compute betweenness centrality (station removal impact)
3. Perform failure analysis: remove each station, recompute λ₂
4. Identify connected components
5. Find network bottlenecks

**Deliverables:**
```
results/
├── centrality_rankings.csv    # station_id, name, centrality_score
├── failure_analysis.csv       # station removal → Δλ₂
├── connected_components.txt
└── bottleneck_analysis.txt
```

**Python Skeleton:**
```python
# scripts/3_centrality_analysis.py
import networkx as nx
import pandas as pd

def eigenvector_centrality(A):
    """Compute from largest eigenvector"""
    eigs_vals, eigs_vecs = np.linalg.eig(A)
    largest_idx = np.argmax(eigs_vals)
    centrality = np.abs(eigs_vecs[:, largest_idx])
    return centrality / centrality.sum()

def failure_analysis(A, stations_df):
    """Remove each station, measure algebraic connectivity drop"""
    results = []
    for i in range(A.shape[0]):
        A_removed = np.delete(np.delete(A, i, axis=0), i, axis=1)
        lambda2_after = algebraic_connectivity(A_removed)
        results.append({
            'station': stations_df.iloc[i]['name'],
            'centrality_loss': lambda2_before - lambda2_after
        })
    return pd.DataFrame(results)

if __name__ == '__main__':
    A = np.load('data/adjacency.npy')
    stations_df = pd.read_csv('data/stations.csv')
    
    # Centrality
    centrality = eigenvector_centrality(A)
    
    # Failure analysis
    failures = failure_analysis(A, stations_df)
    
    # Connected components
    G = nx.from_numpy_array(A)
    components = list(nx.connected_components(G))
    
    print(f"Network connected: {nx.is_connected(G)}")
    print(f"Top 5 central stations:")
    print(failures.nlargest(5, 'centrality_loss'))
```

### Phase 4: Visualization & Interpretation (Week 5-6)

**Objective:** Create compelling visualizations and write interpretation

**Visualizations:**

1. **Network graph:** Stations as nodes, connections as edges
   - Color stations by eigenvector centrality
   - Size by degree
   - Overlay on actual Ireland map
   
2. **Eigenvalue spectrum plot:** λ₁, λ₂, ..., λₙ
   
3. **Failure impact heatmap:** Station removal → Δλ₂
   
4. **Spectral layout:** Use 2nd & 3rd eigenvectors as coordinates

**Python Libraries:**
```python
import matplotlib.pyplot as plt
import networkx as nx
import seaborn as sns
import folium  # Interactive maps

# Example: Network visualization
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 8))

# Left: Network graph with centrality coloring
G = nx.from_numpy_array(A)
pos = nx.spring_layout(G, seed=42)
centrality = eigenvector_centrality(A)
nx.draw_networkx_nodes(G, pos, node_color=centrality, cmap='hot', ax=ax1)
nx.draw_networkx_edges(G, pos, alpha=0.2, ax=ax1)
ax1.set_title('Irish Rail Network\n(node color = eigenvector centrality)')

# Right: Eigenvalue spectrum
ax2.bar(range(len(eigenvalues)), eigenvalues)
ax2.set_xlabel('Eigenvalue index')
ax2.set_ylabel('λᵢ')
ax2.set_title(f'Adjacency matrix spectrum\n(λ₁={eigenvalues[0]:.2f}, λ₂={eigenvalues[1]:.2f})')

plt.tight_layout()
plt.savefig('results/network_analysis.png', dpi=300)
```

### Phase 5: Report Writing & Submission (Week 7-8)

**Structure (8-12 pages):**

1. **Introduction** (1 page)
   - Why network analysis matters
   - Project scope
   
2. **Mathematical Background** (2 pages)
   - Adjacency matrix definition
   - Laplacian matrix
   - Eigenvalue interpretation
   - Rachel's pattern matrix research relevance
   
3. **Data & Methods** (1-2 pages)
   - Data sources (Overpass API, validation)
   - Network construction
   - Eigenvalue computation methods
   - Software tools used
   
4. **Results** (2-3 pages)
   - Spectral metrics (λ₁, λ₂, algebraic connectivity)
   - Central stations ranking
   - Failure analysis (critical points)
   - Visualizations embedded
   
5. **Interpretation & Insights** (1-2 pages)
   - What do eigenvalues reveal about Irish rail?
   - Network resilience assessment
   - Practical implications for infrastructure
   - Connection to Rachel's research (rank properties)
   
6. **Conclusion** (0.5 page)
   
7. **References & Code Appendix**
   - Links to data sources
   - GitHub repo link
   - Key code snippets

**Submit:**
- PDF report
- Python scripts (clean, commented)
- GitHub repository (public or private, with README)
- Optional: Interactive visualization (HTML/D3.js)

---

## Assessment Criteria

Based on Rachel's course structure and academic standards:

| Criterion | Weight | Details |
|-----------|--------|---------|
| **Mathematical Correctness** | 25% | Accurate use of eigenvalues, eigenvectors, rank; proper method choice |
| **Data Quality & Validation** | 20% | Appropriate data sources; validation steps; clean processing |
| **Implementation** | 20% | Code clarity; reproducibility; proper libraries used; no errors |
| **Analysis Depth** | 20% | Meaningful interpretation; connection to real-world rail; insight beyond computation |
| **Presentation** | 15% | Clear writing; quality visualizations; professional format; alignment with MA283 concepts |

### Bonus Points

- Using Rust or C++ with proper performance analysis
- Advanced visualization (interactive D3.js map)
- Extending analysis (failure scenarios, optimization proposals)
- Submitting pull request to open-source spectral analysis projects
- Presenting findings to Rachel in office hours

---

## Timeline

### Week 1 (Jan 28 - Feb 3)

**Tasks:**
- Set up GitHub repo
- Install Python environment (numpy, scipy, networkx, pandas)
- First Overpass API query (manual test in Overpass Turbo)
- Begin data acquisition script

**Deliverable:** `scripts/1_data_acquisition.py` (skeleton with API calls)

### Week 2 (Feb 4 - Feb 10)

**Tasks:**
- Complete data acquisition & cleaning
- Validate against data.gov.ie
- Build adjacency matrix
- Export `stations.csv`, `edges.csv`, `adjacency.npy`

**Deliverable:** Clean data files + validation report

### Week 3 (Feb 11 - Feb 17)

**Tasks:**
- Implement spectral analysis (`scripts/2_spectral_analysis.py`)
- Compute all eigenvalues (dense methods for n ≤ 120)
- Compute Laplacian eigenvalues
- Extract key metrics

**Deliverable:** `results/spectral_metrics.json`, eigenvalue plots

**Note:** Lecture 11 (Rank) happens Feb 18 - sync your analysis!

### Week 4 (Feb 18 - Feb 24)

**Tasks:**
- Implement centrality analysis (`scripts/3_centrality_analysis.py`)
- Compute eigenvector centrality
- Failure analysis (station removal impact)
- Identify critical nodes

**Deliverable:** Centrality rankings, failure heatmap

**Note:** Midterm test March 11 - review eigenvector concepts

### Week 5 (Feb 25 - Mar 3)

**Tasks:**
- Create visualizations (`scripts/4_visualizations.py`)
- Network graph with centrality coloring
- Eigenvalue spectrum plot
- Failure analysis heatmap
- Spectral layout (eigenvectors as coordinates)

**Deliverable:** High-quality PNG/PDF figures

### Week 6 (Mar 4 - Mar 10)

**Tasks:**
- Begin report writing
- Introduction + Mathematical background
- Methods section (data + algorithms)

**Deliverable:** First draft (sections 1-3)

**Note:** Midterm test March 11 - last week before exam-prep pressure

### Week 7 (Mar 11 - Mar 17)

**Tasks:**
- Results section (with embedded visualizations)
- Interpretation section (connect to Rachel's research)
- Conclusion

**Deliverable:** Complete first draft

### Week 8 (Mar 18 - Mar 24)

**Tasks:**
- Revision & polishing
- Code cleanup (comments, docstrings)
- Final visualizations
- GitHub repo finalization

**Deliverable:** Final PDF report + GitHub repo ready

**Deadline:** Submit before final exam prep (check Rachel's announcement for exact date)

---

## Lecture Alignment Checklist

Use this to verify you've covered all required MA283 content:

- [ ] **Lecture 3-5:** Gauss-Jordan & RREF (for rank computation in failure analysis)
- [ ] **Lecture 6:** Matrix multiplication (eigenvalue computation: Av = λv)
- [ ] **Lecture 7:** Linear transformations (network as linear map ℝⁿ → ℝⁿ)
- [ ] **Lecture 11:** Rank (connectivity status: rank(L) = n-1 iff connected)
- [ ] **Lecture 13:** Change of basis (eigenvectors as alternative basis)
- [ ] **Lecture 14:** Eigenvectors (core to spectral analysis)
- [ ] **Chapter 3:** Eigenvectors & similarity (spectral decomposition)
- [ ] **Chapter 4:** Inner products (orthogonal eigenvectors for symmetric A)

---

## Files & Repository Structure

```
ma283-linear-alg/
├── README.md                          # Quick start guide
├── PROJECT_OUTLINE.md                 # This file
│
├── scripts/
│   ├── 1_data_acquisition.py          # Overpass API → clean CSV
│   ├── 2_spectral_analysis.py         # Eigenvalue computation
│   ├── 3_centrality_analysis.py       # Eigenvector centrality + failure
│   ├── 4_visualizations.py            # Network graphs + plots
│   └── utils.py                       # Helper functions
│
├── data/
│   ├── stations.csv                   # id, name, lat, lon, service_type
│   ├── edges.csv                      # src_id, dst_id, distance
│   ├── adjacency.npy                  # n×n NumPy array (binary)
│   └── validation.txt                 # Data source cross-checks
│
├── results/
│   ├── spectral_metrics.json          # λ₁, λ₂, algebraic_connectivity
│   ├── centrality_rankings.csv        # Top stations by importance
│   ├── failure_analysis.csv           # Station removal → Δλ₂
│   ├── network_analysis.png           # Network graph visualization
│   ├── eigenvalue_spectrum.png        # Spectral plot
│   └── failure_heatmap.png            # Δλ₂ by station removal
│
├── report/
│   ├── ireland_rail_spectral_analysis.pdf
│   ├── ireland_rail_spectral_analysis.tex  (if LaTeX)
│   └── figures/                       # High-res versions of plots
│
├── environment.yml                    # Conda dependencies
├── requirements.txt                   # Pip dependencies
│
└── .gitignore
```

---

## Key References

### Rachel's Course Materials
- Lecture slides: http://rkq.ie/linear-algebra/
- Chapter 3: Linear transformations, eigenvectors and similarity
- Chapter 4: Inner products, orthogonality and projections

### Rachel's Research
- Pattern matrix rank properties (her specialty)
- Graph Laplacian applications
- Spectral graph theory fundamentals

### Technical References
- Overpass API: https://wiki.openstreetmap.org/wiki/Overpass_API
- Python NetworkX: https://networkx.org/
- SciPy Eigenvalue Solvers: https://docs.scipy.org/doc/scipy/reference/linalg.html#matrix-equations

### Irish Rail Data
- OpenRailwayMap: https://www.openrailwaymap.org/
- data.gov.ie TOA21: https://ws.cso.ie/
- Wikipedia Irish Railways: https://en.wikipedia.org/wiki/Rail_transport_in_Ireland

---

## Next Steps

1. **This week:** Set up GitHub repo, create Python environment
2. **Next week:** Run first Overpass API query, get station data
3. **Week after:** Build adjacency matrix, compute eigenvalues
4. **Ongoing:** Sync analysis with lecture content (especially Lectures 11, 13-14)
5. **Weeks 6-8:** Write report, finalize visualizations

**Contact:** Rachel Quinlan (rachel.quinlan@universityofgalway.ie)

---

**This is a genuinely excellent project that showcases mastery of MA283 concepts applied to a real-world system.** 🚄🇮🇪

