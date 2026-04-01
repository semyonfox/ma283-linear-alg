#include "Analysis.hpp"

#include <algorithm>

DatasetMetrics analyzeRail(const std::string& datasetName, IrelandRail& rail) {
    DatasetMetrics m;
    m.name = datasetName;
    m.stations = rail.getNetworkSize();
    m.edges = rail.edgeCount();
    m.isolated = rail.isolatedStationCount();
    m.rankL = rail.connectivityRank();
    m.components = rail.componentCount();
    m.cycleRank = rail.cycleRank();
    m.lambda1Adj = rail.leadingAdjacencyEigenvalue();
    m.lambda2Lap = rail.algebraicConnectivity();
    return m;
}

std::set<std::string> dartStationNames() {
    return {
        "Howth", "Howth Junction", "Raheny", "Harmonstown", "Killester",
        "Clontarf Road", "Drumcondra", "Dublin Connolly", "Docklands",
        "Tara Street", "Dublin Pearse", "Grand Canal Dock", "Lansdowne Road",
        "Sandymount", "Sydney Parade", "Booterstown", "Blackrock", "Seapoint",
        "Salthill and Monkstown", "Dun Laoghaire", "Glenageary", "Dalkey",
        "Killiney", "Shankill", "Bray", "Greystones"
    };
}

std::vector<Station> filterByNameSet(const std::vector<Station>& all, const std::set<std::string>& names, bool keepMatches) {
    std::vector<Station> filtered;
    filtered.reserve(all.size());
    for (const auto& station : all) {
        const bool isMatch = names.find(station.name) != names.end();
        if ((keepMatches && isMatch) || (!keepMatches && !isMatch)) {
            filtered.push_back(station);
        }
    }
    return filtered;
}

int countCrossSystemEdges(const IrelandRail& rail, const std::set<std::string>& dartNames, double eps) {
    const auto& stations = rail.getStations();
    const Matrix& adjacency = rail.getAdjacency();
    const int n = static_cast<int>(stations.size());

    int crossEdges = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (adjacency.get(i, j) <= eps) {
                continue;
            }
            const bool iDart = dartNames.find(stations[i].name) != dartNames.end();
            const bool jDart = dartNames.find(stations[j].name) != dartNames.end();
            if (iDart != jDart) {
                ++crossEdges;
            }
        }
    }
    return crossEdges;
}

std::vector<Edge> removeTopWeightedEdges(const std::vector<Edge>& edges, int removeCount) {
    if (removeCount <= 0 || removeCount >= static_cast<int>(edges.size())) {
        return edges;
    }

    std::vector<Edge> sorted = edges;
    std::sort(sorted.begin(), sorted.end(), [](const Edge& lhs, const Edge& rhs) {
        return lhs.weight > rhs.weight;
    });

    std::vector<Edge> trimmed;
    trimmed.reserve(sorted.size() - removeCount);
    for (int i = removeCount; i < static_cast<int>(sorted.size()); ++i) {
        trimmed.push_back(sorted[i]);
    }
    return trimmed;
}
