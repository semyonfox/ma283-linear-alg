# Data Sources Guide

How to get Irish rail network data from APIs.

---

## Overview

We need two types of data:

1. **Stations** (120 total)
   - ID, name, latitude, longitude, service type

2. **Edges** (150+ connections)
   - Source station, destination station, distance/travel time

---

## Source 1: Overpass API (PRIMARY)

**Why:** Complete, authoritative, real-time, free, no authentication

### Query Method 1: Visual Builder (Easiest)

1. Go to: https://overpass-turbo.eu/
2. Click "Wizard" button
3. Type: `railway=station in Ireland`
4. Click "Build"
5. Click "Run"
6. Export → CSV

### Query Method 2: Direct Query

Paste into https://overpass-turbo.eu/ query box:

```overpass
[bbox:51.3,-10.5,55.5,-5.3];
(
  node["railway"="station"](bbox);
  way["railway"~"rail|light_rail|tram"](bbox);
);
out center;
```

Then export as CSV.

### Query Method 3: Command Line

```bash
# Download stations
curl -X POST \
  -d '[bbox:51.3,-10.5,55.5,-5.3];node["railway"="station"](bbox);out center;' \
  https://overpass-api.de/api/interpreter \
  -o stations_raw.json

# Convert JSON to CSV (you'll need a script for this)
python3 scripts/overpass_to_csv.py stations_raw.json
```

---

## Processing Overpass Data

### Step 1: Export CSV from Overpass Turbo

File format will be:
```
id,lat,lon,name,type
1,53.34,-6.25,"Dublin Heuston","station"
2,53.12,-6.10,"Athenry","station"
...
```

### Step 2: Save to Project

```bash
# Save stations
cp ~/Downloads/overpass_stations.csv data/stations.csv

# Extract edges from ways
# (Need a script to parse connections - see below)
```

### Step 3: Extract Edges

The hardest part: Overpass returns ways (tracks), but we need edges (station-to-station connections).

**Script to convert:**

```python
# scripts/extract_edges.py
import json
import csv

def extract_edges(stations_json, ways_json):
    """Extract station-to-station edges from OSM ways"""
    edges = []
    
    # Parse stations
    stations = {}
    with open(stations_json) as f:
        for line in f:
            geom = json.loads(line)
            stations[geom['id']] = geom
    
    # Parse ways (track segments)
    with open(ways_json) as f:
        for line in f:
            way = json.loads(line)
            nodes = way['nodes']
            
            # Create edges between consecutive stations
            for i in range(len(nodes) - 1):
                if nodes[i] in stations and nodes[i+1] in stations:
                    edges.append({
                        'src': nodes[i],
                        'dst': nodes[i+1],
                        'distance': compute_distance(
                            stations[nodes[i]],
                            stations[nodes[i+1]]
                        )
                    })
    
    return edges

# Write CSV
with open('data/edges.csv', 'w') as f:
    writer = csv.DictWriter(f, fieldnames=['src', 'dst', 'distance'])
    writer.writeheader()
    for edge in extract_edges(...):
        writer.writerow(edge)
```

---

## Source 2: Validation - data.gov.ie

**Why:** Official government data to verify our extraction

**Dataset:** TOA21 - Rail Infrastructure

**Access:**
```bash
# Download CSV
curl -o irish_rail_stats.csv \
  "https://ws.cso.ie/public/api.restful/PxStat.Data.Cube_API.ReadDataset/TOA21/CSV/1.0/en"

# Check: Should match our station count (~120) and edge count (~150)
```

**Use for validation:**
- Total stations: `wc -l data/stations.csv` should ≈ 120
- Total edges: `wc -l data/edges.csv` should ≈ 150

---

## Source 3: Cross-Check - Wikipedia

**Purpose:** Validate station names and service types

```bash
# Manual check
# Go to: https://en.wikipedia.org/wiki/List_of_railway_stations_in_Ireland
# Compare station names and locations with our data
```

---

## Expected Data Format

### data/stations.csv

```csv
id,name,lat,lon,service_type
1,Dublin Heuston,53.644,-6.292,mainline
2,Dublin Connolly,53.362,-6.248,dart
3,Dublin Pearse,53.346,-6.262,dart
4,Athenry,53.296,-8.740,mainline
...
```

**Fields:**
- `id` - Unique integer identifier
- `name` - Station name (string)
- `lat` - Latitude (decimal degrees)
- `lon` - Longitude (decimal degrees)
- `service_type` - `mainline`, `dart`, `commuter`, `luas`, etc.

**Expected count:** 120 stations

### data/edges.csv

```csv
src,dst,distance_km
1,2,5.2
1,3,4.8
2,3,2.1
2,4,95.3
...
```

**Fields:**
- `src` - Source station ID
- `dst` - Destination station ID
- `distance_km` - Distance in kilometers (optional, can use 1.0 for unweighted)

**Expected count:** 150+ edges

---

## Quick Start: Use Test Data

For initial testing, I've provided minimal data:

```bash
# Copy test data
cp data/ireland_rail_raw.csv data/stations.csv

# Create simple edges
cat > data/edges.csv << 'EOF'
src,dst,distance_km
1,2,5.0
2,3,10.0
3,4,15.0
...
EOF
```

Later replace with real Overpass data.

---

## Troubleshooting

### "No data found" from Overpass

- Check your internet connection
- Verify bounding box: `[bbox:51.3,-10.5,55.5,-5.3]` is Ireland
- Try the visual builder instead of raw query
- Check Overpass API status: https://overpass-api.de/

### Mismatched station/edge counts

- Verify CSV headers are correct
- Check for duplicate stations
- Ensure edges reference valid station IDs
- Use a Python script to validate

### Missing connections between stations

- Overpass may not have all track data
- Fill in major routes manually
- Focus on main network first, expand later

---

## Timeline

- **This week:** Get Overpass data, validate format
- **Next week:** Load into program and build adjacency matrix
- **Week after:** Verify rank(L) = 119 for connectivity

---

## Files to Create

```
data/
├── stations.csv          ← From Overpass API
├── edges.csv             ← Extracted from Overpass ways
└── README.txt            ← Data source documentation
```

---

**Next:** See [05_ALGORITHMS.md](05_ALGORITHMS.md) to understand how we'll use this data.
