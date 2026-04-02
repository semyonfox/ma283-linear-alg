#include "Analysis.hpp"
#include "Outputs.hpp"
#include "RailNetwork.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// Quick helper to check if a file exists
static bool fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

int main(int argc, char** argv) {
    std::cout << "=== Ireland Rail Linear Algebra Analysis ===\n\n";

    try {
        std::string stationsPath = "data/stations.csv";
        std::string edgesPath;
        if (argc >= 2) {
            stationsPath = argv[1];
        }
        if (argc >= 3) {
            edgesPath = argv[2];
        }

        if (!fileExists(stationsPath)) {
            throw std::runtime_error("missing station input file: " + stationsPath);
        }

        std::vector<DatasetMetrics> metrics;

        if (!edgesPath.empty()) {
            if (!fileExists(edgesPath)) {
                throw std::runtime_error("missing edge input file: " + edgesPath);
            }

            IrelandRail baseline;
            baseline.loadStationsFromCSV(stationsPath);
            baseline.loadEdgesFromCSV(edgesPath);
            baseline.buildAdjacencyMatrix();
            baseline.buildLaplacian();
            metrics.push_back(analyzeRail("baseline", baseline));

            // Scenario: remove top 10% of highest-confidence edges
            std::vector<Edge> scenarioEdges = baseline.getEdges();
            const int removeCount = std::max(1, static_cast<int>(scenarioEdges.size() / 10));
            scenarioEdges = removeTopWeightedEdges(scenarioEdges, removeCount);

            IrelandRail scenario;
            scenario.loadStationsFromCSV(stationsPath);
            scenario.loadEdges(scenarioEdges);
            scenario.buildAdjacencyMatrix();
            scenario.buildLaplacian();
            metrics.push_back(analyzeRail("scenario_10pct_removed", scenario));

            for (const auto& metric : metrics) {
                printMetrics(metric);
            }

            writeClustersCsv("results/clusters.csv", "baseline", baseline);
            writeMetricsCsv("results/metrics.csv", metrics);
            std::cout << "Wrote cluster assignments to results/clusters.csv\n";
            std::cout << "Wrote dataset comparison metrics to results/metrics.csv\n";
            return 0;
        }

        IrelandRail base;
        base.loadStationsFromCSV(stationsPath);
        const auto allStations = base.getStations();

        const auto dartNames = dartStationNames();
        const auto dartStations = filterByNameSet(allStations, dartNames, true);
        const auto nonDartStations = filterByNameSet(allStations, dartNames, false);

        const int neighbors = 2;
        IrelandRail allRail;
        allRail.loadStations(allStations);
        allRail.buildAdjacencyByProximity(neighbors);
        allRail.buildLaplacian();
        metrics.push_back(analyzeRail("all_stations", allRail));

        IrelandRail dartRail;
        dartRail.loadStations(dartStations);
        dartRail.buildAdjacencyByProximity(neighbors);
        dartRail.buildLaplacian();
        metrics.push_back(analyzeRail("dart_core", dartRail));

        IrelandRail nonDartRail;
        nonDartRail.loadStations(nonDartStations);
        nonDartRail.buildAdjacencyByProximity(neighbors);
        nonDartRail.buildLaplacian();
        metrics.push_back(analyzeRail("non_dart", nonDartRail));

        for (const auto& metric : metrics) {
            printMetrics(metric);
        }

        const int crossLinks = countCrossSystemEdges(allRail, dartNames);
        std::cout << "\n[dart_vs_non_dart_linkage]\n";
        std::cout << "cross-system edges: " << crossLinks << "\n";
        std::cout << (crossLinks > 0
                ? "DART and non-DART subsets link up in the combined graph.\n"
                : "DART and non-DART subsets do not link up in the combined graph.\n");

        writeClustersCsv("results/clusters.csv", "all_stations", allRail);
        writeMetricsCsv("results/metrics.csv", metrics);
        std::cout << "\nWrote cluster assignments to results/clusters.csv\n";
        std::cout << "Wrote dataset comparison metrics to results/metrics.csv\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
