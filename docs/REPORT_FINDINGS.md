# MA283 Rail Network Report Draft

Date: 2026-03-31

## 1) Goal

This project applies linear algebra and graph methods to Irish Rail data to measure:

- connectivity of the network
- whether the network has loops/cycles
- whether stations are isolated in observed service data
- structural differences between DART and non-DART subsets

## 2) Data used

Three dataset variants were analyzed:

1. **Proximity graph (derived from station coordinates)**
   - `data/stations.csv`
   - Edges built with k-nearest-neighbor proximity (k=2)

2. **Raw service graph (from homelab train movements, direct code mapping)**
   - `data/stations_service.csv`
   - `data/edges_service.csv`

3. **Cleaned service graph (canonical station mapping + dedup of messy station variants)**
   - `data/stations_service_clean.csv`
   - `data/edges_service_clean.csv`

## 3) Linear algebra / graph metrics

For each graph with adjacency matrix `A`, degree matrix `D`, and Laplacian `L = D - A`:

- **rank(L)**
- **components** = `n - rank(L)`
- **isolated stations** = count of rows with degree 0
- **cycle rank** = `m - n + c` where `m=edges`, `n=stations`, `c=components`
- **lambda_1(A)** = dominant eigenvalue of adjacency
- **lambda_2(L)** = algebraic connectivity (second smallest Laplacian eigenvalue)

Interpretation used:

- `lambda_2(L) > 0` implies globally connected graph
- `lambda_2(L) = 0` implies disconnected graph
- cycle rank `> 0` implies at least one loop

## 4) Results

### 4.1 Proximity model (`make run`)

- **all_stations**: `n=167`, `m=306`, isolated `=12`, `rank(L)=152`, components `=15`, cycle rank `=154`, `lambda_2(L)=0`
- **dart_core**: `n=26`, `m=52`, isolated `=0`, `rank(L)=25`, components `=1`, cycle rank `=27`, `lambda_2(L)=0.025599`
- **non_dart**: `n=141`, `m=254`, isolated `=12`, `rank(L)=126`, components `=15`, cycle rank `=128`, `lambda_2(L)=0`
- cross-system linkage in combined graph: **23** DART/non-DART edges

### 4.2 Raw service model (before cleanup)

- **service_graph**: `n=171`, `m=120`, isolated `=27`, `rank(L)=119`, components `=52`, cycle rank `=1`, `lambda_2(L)=0`

### 4.3 Cleaned service model (after canonical mapping)

- **service_graph**: `n=161`, `m=162`, isolated `=5`, `rank(L)=155`, components `=6`, cycle rank `=7`, `lambda_2(L)=0`

Remaining isolated stations in cleaned service graph:

- Ballycullane
- Bridgetown
- Campile
- Dunmurray
- Wellingtonbridge

## 5) Observations

1. **Data cleaning materially changes network conclusions.**
   - Isolated stations dropped from 27 to 5.
   - Components dropped from 52 to 6.

2. **DART subset is structurally cohesive in the proximity model.**
   - `lambda_2(L) > 0` and components `=1` indicate strong connectivity.

3. **Whole-network graphs are still disconnected in this snapshot.**
   - `lambda_2(L)=0` for all-stations proximity and service-based models.

4. **Loops are present in all models.**
   - cycle rank is positive in all analyses.

5. **Not all isolated results are errors.**
   - The 5 remaining isolated cleaned stations currently have no movement observations in the ingested window.

## 6) Why some stations looked incorrectly isolated before cleanup

The source data contains station-code and naming inconsistencies (duplicates and aliases). Direct code-only mapping misses valid movement links. Canonical station-name mapping and dedup significantly improves graph realism.

## 7) Current limitations

- Service graph quality depends on observed time window and API ingestion coverage.
- Weighting currently uses traversal counts directly; this can dominate eigenvalue scales.
- Some out-of-network or special-case codes may still need alias rules.

## 8) Recommended next steps for final submission

1. Include a short section in `note.pdf` explaining how cleanup changed conclusions (raw vs cleaned comparison).
2. Add one small worked matrix example in the final note to align with MA283 style.
3. Add citations for data source and method choices in the final PDF.

## 9) Completion status against project plan

Implemented now in code and outputs:

- A, D, L construction pipeline
- Laplacian spectral metrics including `lambda_2`
- Fiedler-vector clustering export to `results/clusters.csv`
- scenario comparison (remove top 10% highest-weight service edges)
- visual exports:
  - `results/service_graph_clean.png`
  - `results/analysis_comparison.png`

Still pending for full submission polish:

- final `note.pdf` (writeup packaging)
