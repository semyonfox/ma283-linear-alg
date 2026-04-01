# DATA DIRECTORY

## Purpose

This directory stores input graph data for the rail-network analysis.

## Expected Files

1. stations.csv
   Columns:
   id,name,lat,lon,service_type

2. edges.csv
   Columns:
   src,dst,distance_km

## Notes

- These files are not committed yet in the current repo state.
- Keep files small enough for local testing, then scale up.
- If using weighted edges, put weights in distance_km (or rename consistently).
- `stations.csv` can be generated from
  `/home/semyon/code/personal/irish-rail-nabber/network_graphs/irish_rail_stations.json`
  using a simple JSON-to-CSV conversion.

## Minimal Example

stations.csv
id,name,lat,lon,service_type
1,Dublin Heuston,53.346,-6.292,mainline
2,Athenry,53.296,-8.743,mainline
3,Galway,53.274,-9.048,mainline

edges.csv
src,dst,distance_km
1,2,171.0
2,3,25.0

## Validation Checklist

- every edge endpoint exists in stations.csv
- no duplicate station ids
- no self loops unless you explicitly model them
- undirected edges are represented consistently

## Data Sources

- Overpass API / OpenStreetMap
- Transport for Ireland GTFS
- data.gov.ie datasets

## Academic Note

Document where each dataset came from and cite it in your report.
