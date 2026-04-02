#include "Outputs.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

void printMetrics(const DatasetMetrics& m) {
    std::cout << "\n[" << m.name << "]\n";
    std::cout << "edge removal (%): " << m.removalPercent << "\n";
    std::cout << "stations: " << m.stations << "\n";
    std::cout << "edges: " << m.edges << "\n";
    std::cout << "isolated stations: " << m.isolated << "\n";
    std::cout << "rank(L): " << m.rankL << "\n";
    std::cout << "components: " << m.components << "\n";
    std::cout << "cycle rank (m-n+c): " << m.cycleRank << " -> "
              << (m.cycleRank > 0 ? "has loops" : "no loops") << "\n";
    std::cout << "lambda1(A): " << std::fixed << std::setprecision(6) << m.lambda1Adj << "\n";
    std::cout << "lambda2(L): " << std::fixed << std::setprecision(6) << m.lambda2Lap << " -> "
              << (m.lambda2Lap > 1e-9 ? "linked" : "not globally linked") << "\n";
}

void writeMetricsCsv(const std::string& path, const std::vector<DatasetMetrics>& allMetrics) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("failed to open metrics output: " + path);
    }

    out << "dataset,removal_percent,stations,edges,isolated_stations,rank_laplacian,components,cycle_rank,lambda1_adjacency,lambda2_laplacian,linked,has_loops\n";
    for (const auto& m : allMetrics) {
        out << m.name << ","
            << m.removalPercent << ","
            << m.stations << ","
            << m.edges << ","
            << m.isolated << ","
            << m.rankL << ","
            << m.components << ","
            << m.cycleRank << ","
            << std::fixed << std::setprecision(6) << m.lambda1Adj << ","
            << std::fixed << std::setprecision(6) << m.lambda2Lap << ","
            << (m.lambda2Lap > 1e-9 ? "yes" : "no") << ","
            << (m.cycleRank > 0 ? "yes" : "no")
            << "\n";
    }
}

void writeComponentMetricsCsv(const std::string& path, const std::vector<DatasetMetrics>& componentMetrics) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("failed to open component metrics output: " + path);
    }

    out << "component,removal_percent,stations,edges,isolated_stations,rank_laplacian,components,cycle_rank,lambda1_adjacency,lambda2_laplacian,linked,has_loops\n";
    for (const auto& m : componentMetrics) {
        out << m.name << ","
            << m.removalPercent << ","
            << m.stations << ","
            << m.edges << ","
            << m.isolated << ","
            << m.rankL << ","
            << m.components << ","
            << m.cycleRank << ","
            << std::fixed << std::setprecision(6) << m.lambda1Adj << ","
            << std::fixed << std::setprecision(6) << m.lambda2Lap << ","
            << (m.lambda2Lap > 1e-9 ? "yes" : "no") << ","
            << (m.cycleRank > 0 ? "yes" : "no")
            << "\n";
    }
}

void writeClustersCsv(const std::string& path, const std::string& datasetName, const IrelandRail& rail) {
    const auto& stations = rail.getStations();
    const auto fiedler = rail.fiedlerVector();

    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("failed to open clusters output: " + path);
    }

    out << "dataset,station_id,station_name,fiedler_value,cluster\n";
    for (int i = 0; i < static_cast<int>(stations.size()); ++i) {
        const double value = (i < static_cast<int>(fiedler.size())) ? fiedler[i] : 0.0;
        const int cluster = (value >= 0.0) ? 1 : 0;
        out << datasetName << ","
            << stations[i].id << ","
            << stations[i].name << ","
            << std::fixed << std::setprecision(8) << value << ","
            << cluster << "\n";
    }
}
