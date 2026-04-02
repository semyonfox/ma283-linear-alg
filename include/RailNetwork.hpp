#ifndef RAIL_NETWORK_HPP
#define RAIL_NETWORK_HPP

#include "Matrix.hpp"

#include <string>
#include <unordered_map>
#include <vector>

struct Station {
    int id;
    std::string name;
    double lat;
    double lon;
    std::string serviceType;
};

struct Edge {
    int src;
    int dst;
    double weight;
};

class IrelandRail {
private:
    std::vector<Station> stations;
    std::vector<Edge> edges;
    std::unordered_map<int, int> idToIndex;

    Matrix adjacency;
    Matrix degree;
    Matrix laplacian;

public:
    IrelandRail();

    void loadStationsFromCSV(const std::string& filename);
    void loadStations(const std::vector<Station>& inputStations);
    void loadEdgesFromCSV(const std::string& filename);
    void loadEdges(const std::vector<Edge>& inputEdges);
    void buildAdjacencyMatrix();
    void buildAdjacencyByProximity(int neighbors = 1);
    void buildLaplacian();

    int getNetworkSize() const;
    int edgeCount(double eps = 1e-12) const;
    int isolatedStationCount(double eps = 1e-12) const;
    int componentCount() const;
    int cycleRank() const;
    double algebraicConnectivity(double eps = 1e-9) const;
    std::vector<double> fiedlerVector(double eps = 1e-9) const;
    int connectivityRank() const;
    double leadingAdjacencyEigenvalue() const;

    const std::vector<Station>& getStations() const;
    const std::vector<Edge>& getEdges() const;
    const Matrix& getAdjacency() const;
    const Matrix& getDegree() const;
    const Matrix& getLaplacian() const;
};

#endif
