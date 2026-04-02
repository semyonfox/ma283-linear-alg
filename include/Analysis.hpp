#ifndef ANALYSIS_HPP
#define ANALYSIS_HPP

#include "RailNetwork.hpp"

#include <set>
#include <string>
#include <vector>

struct DatasetMetrics {
    std::string name;
    int removalPercent;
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
std::vector<DatasetMetrics> analyzeComponents(
    const std::string& datasetName,
    const IrelandRail& rail,
    int removalPercent = 0,
    double eps = 1e-12
);
std::set<std::string> dartStationNames();
std::vector<Station> filterByNameSet(const std::vector<Station>& all, const std::set<std::string>& names, bool keepMatches);
int countCrossSystemEdges(const IrelandRail& rail, const std::set<std::string>& dartNames, double eps = 1e-12);
std::vector<Edge> removeTopWeightedEdges(const std::vector<Edge>& edges, int removeCount);

#endif
