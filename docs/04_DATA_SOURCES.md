# Data Sources Guide

This document describes practical data inputs for the current C++ project.

## Required Input Shape

The code path is designed around two CSV files:

- `data/stations.csv`
- `data/edges.csv`

Expected headers:

```csv
id,name,lat,lon,service_type
```

```csv
src,dst,distance_km
```

## Source A: Overpass API (OpenStreetMap)

Best for topology and station coordinates.

Tool:

- https://overpass-turbo.eu/

Example station query:

```overpass
[bbox:51.3,-10.5,55.5,-5.3];
node["railway"="station"](bbox);
out center;
```

Use ways/relations to derive edges, then map to station ids.

## Source B: Transport for Ireland GTFS

Useful for route and schedule-based weighting.

- https://www.transportforireland.ie/transitData/PT_Data.html
- https://www.transportforireland.ie/transitData/Data/GTFS_All.zip

Common files:

- `stops.txt`
- `trips.txt`
- `stop_times.txt`

## Source C: data.gov.ie

Good for cross-checking counts and metadata.

- https://data.gov.ie/

## Practical Workflow

1. Build a station list with stable integer ids.
2. Build an undirected edge list between station ids.
3. Export to `data/stations.csv` and `data/edges.csv`.
4. Verify integrity checks before running analysis.

## Integrity Checks

- every edge endpoint exists in stations.csv
- no duplicate station ids
- no malformed numeric fields
- optional: no duplicate undirected edges

## Keep Scope Tight

For learning and debugging, start with a small graph (10-30 stations), then
scale up once matrix and spectral outputs are correct.
