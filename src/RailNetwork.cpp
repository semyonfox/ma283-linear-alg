#include "RailNetwork.hpp"

#include <algorithm>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <cmath>

namespace {

std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> cells;
    std::stringstream ss(line);
    std::string cell;
    while (std::getline(ss, cell, ',')) {
        cells.push_back(cell);
    }
    return cells;
}

double degToRad(double degrees) {
    return degrees * 3.14159265358979323846 / 180.0;
}

double haversineKm(const Station& a, const Station& b) {
    static constexpr double kEarthRadiusKm = 6371.0;
    const double dLat = degToRad(b.lat - a.lat);
    const double dLon = degToRad(b.lon - a.lon);
    const double lat1 = degToRad(a.lat);
    const double lat2 = degToRad(b.lat);

    const double sinHalfLat = std::sin(dLat / 2.0);
    const double sinHalfLon = std::sin(dLon / 2.0);
    const double h = sinHalfLat * sinHalfLat
        + std::cos(lat1) * std::cos(lat2) * sinHalfLon * sinHalfLon;
    const double c = 2.0 * std::atan2(std::sqrt(h), std::sqrt(1.0 - h));

    return kEarthRadiusKm * c;
}

} // namespace

IrelandRail::IrelandRail()
    : adjacency(0, 0), degree(0, 0), laplacian(0, 0) {}

void IrelandRail::loadStationsFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("failed to open stations file: " + filename);
    }

    stations.clear();
    idToIndex.clear();

    std::string line;
    std::getline(file, line);

    int index = 0;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        const auto cells = splitCSVLine(line);
        if (cells.size() < 5) {
            throw std::runtime_error("invalid stations row: " + line);
        }

        Station station {
            std::stoi(cells[0]),
            cells[1],
            std::stod(cells[2]),
            std::stod(cells[3]),
            cells[4]
        };

        if (idToIndex.find(station.id) != idToIndex.end()) {
            throw std::runtime_error("duplicate station id: " + std::to_string(station.id));
        }

        stations.push_back(station);
        idToIndex[station.id] = index;
        ++index;
    }

    adjacency = Matrix(getNetworkSize(), getNetworkSize());
    degree = Matrix(getNetworkSize(), getNetworkSize());
    laplacian = Matrix(getNetworkSize(), getNetworkSize());
}

void IrelandRail::loadStations(const std::vector<Station>& inputStations) {
    stations = inputStations;
    edges.clear();
    idToIndex.clear();

    for (int i = 0; i < static_cast<int>(stations.size()); ++i) {
        const int id = stations[i].id;
        if (idToIndex.find(id) != idToIndex.end()) {
            throw std::runtime_error("duplicate station id in provided station set");
        }
        idToIndex[id] = i;
    }

    adjacency = Matrix(getNetworkSize(), getNetworkSize());
    degree = Matrix(getNetworkSize(), getNetworkSize());
    laplacian = Matrix(getNetworkSize(), getNetworkSize());
}

void IrelandRail::loadEdgesFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("failed to open edges file: " + filename);
    }
    if (stations.empty()) {
        throw std::runtime_error("load stations before loading edges");
    }

    edges.clear();

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        const auto cells = splitCSVLine(line);
        if (cells.size() < 3) {
            throw std::runtime_error("invalid edges row: " + line);
        }

        const int src = std::stoi(cells[0]);
        const int dst = std::stoi(cells[1]);
        const double weight = std::stod(cells[2]);

        if (idToIndex.find(src) == idToIndex.end() || idToIndex.find(dst) == idToIndex.end()) {
            throw std::runtime_error("edge references unknown station id");
        }
        if (src == dst) {
            continue;
        }

        edges.push_back({src, dst, weight});
    }
}

void IrelandRail::loadEdges(const std::vector<Edge>& inputEdges) {
    if (stations.empty()) {
        throw std::runtime_error("load stations before loading edges");
    }

    edges.clear();
    edges.reserve(inputEdges.size());
    for (const auto& edge : inputEdges) {
        if (edge.src == edge.dst) {
            continue;
        }
        if (idToIndex.find(edge.src) == idToIndex.end() || idToIndex.find(edge.dst) == idToIndex.end()) {
            throw std::runtime_error("edge references unknown station id");
        }
        edges.push_back(edge);
    }
}

void IrelandRail::buildAdjacencyMatrix() {
    const int n = getNetworkSize();
    adjacency = Matrix(n, n);

    for (const auto& edge : edges) {
        const int i = idToIndex.at(edge.src);
        const int j = idToIndex.at(edge.dst);
        const double current = adjacency.get(i, j);
        const double updated = current + edge.weight;
        adjacency.set(i, j, updated);
        adjacency.set(j, i, updated);
    }
}

void IrelandRail::buildAdjacencyByProximity(int neighbors) {
    const int n = getNetworkSize();
    if (n == 0) {
        adjacency = Matrix(0, 0);
        return;
    }

    if (neighbors < 1) {
        throw std::invalid_argument("neighbors must be >= 1");
    }

    const int k = std::min(neighbors, n - 1);
    adjacency = Matrix(n, n);

    for (int i = 0; i < n; ++i) {
        for (int step = 0; step < k; ++step) {
            int best = -1;
            double bestDist = std::numeric_limits<double>::max();

            for (int j = 0; j < n; ++j) {
                if (i == j) {
                    continue;
                }
                if (adjacency.get(i, j) > 0.0) {
                    continue;
                }

                const double dist = haversineKm(stations[i], stations[j]);
                if (dist < bestDist) {
                    bestDist = dist;
                    best = j;
                }
            }

            if (best != -1 && bestDist > 0.0) {
                const double weight = 1.0 / bestDist;
                adjacency.set(i, best, weight);
                adjacency.set(best, i, weight);
            }
        }
    }
}

void IrelandRail::buildLaplacian() {
    const int n = getNetworkSize();
    degree = Matrix(n, n);

    for (int i = 0; i < n; ++i) {
        double rowSum = 0.0;
        for (int j = 0; j < n; ++j) {
            rowSum += adjacency.get(i, j);
        }
        degree.set(i, i, rowSum);
    }

    laplacian = degree - adjacency;
}

int IrelandRail::getNetworkSize() const {
    return static_cast<int>(stations.size());
}

int IrelandRail::edgeCount(double eps) const {
    const int n = adjacency.getRows();
    int count = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (std::abs(adjacency.get(i, j)) > eps) {
                ++count;
            }
        }
    }
    return count;
}

int IrelandRail::isolatedStationCount(double eps) const {
    const int n = adjacency.getRows();
    int isolated = 0;
    for (int i = 0; i < n; ++i) {
        double degreeValue = 0.0;
        for (int j = 0; j < n; ++j) {
            degreeValue += std::abs(adjacency.get(i, j));
        }
        if (degreeValue <= eps) {
            ++isolated;
        }
    }
    return isolated;
}

int IrelandRail::componentCount() const {
    // Number of connected components = n - rank(L)
    // where n = number of stations and rank(L) = rank of Laplacian
    // Key fact: each disconnected piece adds one to n - rank(L)
    // E.g., if rank(L) = 155 and n = 167, then 167 - 155 = 12 components
    const int n = getNetworkSize();
    if (n == 0) {
        return 0;
    }
    const int r = connectivityRank();
    return n - r;
}

int IrelandRail::cycleRank() const {
    // Cycle rank β = m - n + c (Betti number)
    // m = number of edges, n = number of stations, c = number of components
    // Measures internal redundancy: how many independent loops exist?
    // For a tree (no loops): β = 0. For each extra edge, β increases by 1.
    const int n = getNetworkSize();
    if (n == 0) {
        return 0;
    }
    const int m = edgeCount();
    const int c = componentCount();
    return std::max(0, m - n + c);
}

double IrelandRail::algebraicConnectivity(double eps) const {
    // Algebraic connectivity λ₂ = second smallest eigenvalue of Laplacian L
    // Interpretation:
    //   λ₂ = 0  → graph is disconnected (has multiple components)
    //   λ₂ > 0  → graph is connected (all vertices reach each other)
    // λ₂ also measures how "robustly connected" a graph is:
    //   larger λ₂ means harder to disconnect by removing edges
    const int n = getNetworkSize();
    if (n < 2) {
        return 0.0;
    }

    std::vector<double> eigenvalues = laplacian.symmetricEigenvaluesJacobi();
    if (eigenvalues.size() < 2) {
        return 0.0;
    }

    const double lambda2 = eigenvalues[1];
    if (std::abs(lambda2) < eps) {
        return 0.0;
    }
    return lambda2;
}

std::vector<double> IrelandRail::fiedlerVector(double eps) const {
    // Fiedler vector = eigenvector corresponding to λ₂
    // Property: the sign of each Fiedler component indicates cluster membership.
    // Positive-valued stations cluster together, negative-valued stations cluster together.
    // This gives a natural 2-way partition of the graph that minimizes edge cuts.
    const int n = getNetworkSize();
    if (n < 2) {
        return std::vector<double>(n, 0.0);
    }

    const auto decomp = laplacian.symmetricEigenDecompositionJacobi();
    const auto& eigenvalues = decomp.first;
    const auto& eigenvectors = decomp.second;
    if (eigenvalues.size() < 2 || eigenvectors.size() != static_cast<size_t>(n)) {
        return std::vector<double>(n, 0.0);
    }
    if (std::abs(eigenvalues[1]) < eps) {
        return std::vector<double>(n, 0.0);
    }

    std::vector<double> fiedler(n, 0.0);
    for (int i = 0; i < n; ++i) {
        fiedler[i] = eigenvectors[i][1];
    }
    return fiedler;
}

int IrelandRail::connectivityRank() const {
    if (getNetworkSize() == 0) {
        return 0;
    }
    return laplacian.rank();
}

double IrelandRail::leadingAdjacencyEigenvalue() const {
    if (getNetworkSize() == 0) {
        return 0.0;
    }
    return adjacency.largestEigenvalue();
}

const std::vector<Station>& IrelandRail::getStations() const {
    return stations;
}

const std::vector<Edge>& IrelandRail::getEdges() const {
    return edges;
}

const Matrix& IrelandRail::getAdjacency() const {
    return adjacency;
}

const Matrix& IrelandRail::getDegree() const {
    return degree;
}

const Matrix& IrelandRail::getLaplacian() const {
    return laplacian;
}
