#include "Analysis.hpp"

#include <algorithm>
#include <queue>
#include <unordered_set>

DatasetMetrics analyzeRail(const std::string& datasetName, IrelandRail& rail) {
    DatasetMetrics m;
    m.name = datasetName;
    m.removalPercent = 0;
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

std::vector<DatasetMetrics> analyzeComponents(
    const std::string& datasetName,
    const IrelandRail& rail,
    int removalPercent,
    double eps
) {
    const auto& stations = rail.getStations();
    const auto& edges = rail.getEdges();
    const Matrix& adjacency = rail.getAdjacency();
    const int n = static_cast<int>(stations.size());

    if (n == 0) {
        return {};
    }

    // first pass: discover connected components with BFS on adjacency
    std::vector<int> visited(n, 0);
    std::vector<std::vector<int>> components;

    for (int start = 0; start < n; ++start) {
        if (visited[start]) {
            continue;
        }

        std::vector<int> component;
        std::queue<int> q;
        q.push(start);
        visited[start] = 1;

        while (!q.empty()) {
            const int u = q.front();
            q.pop();
            component.push_back(u);

            for (int v = 0; v < n; ++v) {
                if (visited[v]) {
                    continue;
                }
                if (std::abs(adjacency.get(u, v)) <= eps) {
                    continue;
                }
                visited[v] = 1;
                q.push(v);
            }
        }

        components.push_back(component);
    }

    // second pass: build each component as its own subgraph and run the same metrics
    std::vector<DatasetMetrics> perComponent;
    perComponent.reserve(components.size());

    for (int i = 0; i < static_cast<int>(components.size()); ++i) {
        const auto& idx = components[i];

        std::vector<Station> componentStations;
        componentStations.reserve(idx.size());
        std::unordered_set<int> stationIds;
        stationIds.reserve(idx.size());
        for (int k : idx) {
            componentStations.push_back(stations[k]);
            stationIds.insert(stations[k].id);
        }

        std::vector<Edge> componentEdges;
        for (const auto& e : edges) {
            if (stationIds.count(e.src) && stationIds.count(e.dst)) {
                componentEdges.push_back(e);
            }
        }

        IrelandRail subgraph;
        subgraph.loadStations(componentStations);
        subgraph.loadEdges(componentEdges);
        subgraph.buildAdjacencyMatrix();
        subgraph.buildLaplacian();

        DatasetMetrics metrics = analyzeRail(
            datasetName + "_component_" + std::to_string(i + 1),
            subgraph
        );
        metrics.removalPercent = removalPercent;
        perComponent.push_back(metrics);
    }

    std::sort(perComponent.begin(), perComponent.end(), [](const DatasetMetrics& a, const DatasetMetrics& b) {
        if (a.stations != b.stations) {
            return a.stations > b.stations;
        }
        return a.name < b.name;
    });

    return perComponent;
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
