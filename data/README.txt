DATA DIRECTORY
==============

This directory contains the Irish rail network data.

FILES
-----

stations.csv
  Source: Overpass API (OpenStreetMap)
  Format: CSV with headers: id,name,lat,lon,service_type
  Records: ~120 Irish rail stations
  
  Example:
    id,name,lat,lon,service_type
    1,Dublin Heuston,53.644,-6.292,mainline
    2,Athenry,53.296,-8.740,mainline
    ...
  
  Fields:
    id           - Unique integer identifier
    name         - Station name (string)
    lat          - Latitude in decimal degrees
    lon          - Longitude in decimal degrees
    service_type - Type: mainline, dart, commuter, luas, light_rail, etc.

edges.csv
  Source: Derived from Overpass API ways (track segments)
  Format: CSV with headers: src,dst,distance_km
  Records: ~150 track connections
  
  Example:
    src,dst,distance_km
    1,2,5.2
    2,4,95.3
    ...
  
  Fields:
    src           - Source station ID (references stations.csv:id)
    dst           - Destination station ID
    distance_km   - Distance in kilometers (can be 1.0 for unweighted)

ireland_rail_raw.csv
  Original data file from OSi (Ordnance Survey Ireland)
  Not used directly by the program
  Kept for reference

DATA ACQUISITION
----------------

To get fresh data:

1. Visit https://overpass-turbo.eu/
2. Use the Wizard to search for "railway=station in Ireland"
3. Run the query
4. Export as CSV format
5. Save as stations.csv

For edges:
1. Export track data from Overpass (ways with railway tag)
2. Parse the resulting GeoJSON/XML
3. Extract station-to-station connections
4. Save as edges.csv

Or use the Python script (if provided):
  python3 scripts/extract_edges.py overpass_output.json

VALIDATION
----------

To verify data integrity:

  wc -l stations.csv  # Should be ~121 (120 + header)
  wc -l edges.csv     # Should be ~151 (150 + header)
  
  # Check for duplicates
  cut -d, -f1 stations.csv | sort | uniq | wc -l  # Should equal # of stations
  
  # Verify edge references exist
  python3 scripts/validate_edges.py

DATA QUALITY NOTES
------------------

- Overpass API data is community-sourced; small discrepancies may exist
- Ireland's rail network is well-documented, so quality is generally high
- Some historical or closed railways may appear; these can be filtered
- DART (Dublin Area Rapid Transit) stations are well-represented
- Western region (rural) may have fewer details

ALTERNATIVES
-----------

If Overpass is unavailable:
- IrishRail.ie timetables (manual extraction)
- Wikipedia: "List of railway stations in Ireland"
- OpenStreetMap direct download

USAGE IN PROGRAM
----------------

The C++ program expects:
  - data/stations.csv in correct format
  - data/edges.csv in correct format
  - Both files present with valid header rows

Errors will be thrown if:
  - File not found
  - Invalid format
  - Missing required columns
  - Edge references non-existent station ID

See program output for specific error messages.

LICENSE
-------

Data sources:
- Overpass/OpenStreetMap: Open Data Commons license
- data.gov.ie: Creative Commons license
- Wikipedia: Creative Commons license

Your project: Academic use only (MA283 course project)
