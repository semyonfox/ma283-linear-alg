#include "RailNetwork.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

namespace {

std::string writeTempStationsCsv() {
    const std::string path = "/tmp/ma283_stations_test.csv";
    std::ofstream out(path);
    out << "id,name,lat,lon,service_type\n";
    out << "1,Alpha,53.0,-8.0,mainline\n";
    out << "2,Beta,53.01,-8.01,mainline\n";
    out << "3,Gamma,53.02,-8.02,mainline\n";
    out.close();
    return path;
}

void testLoadStationsAndBuildProximityNetwork() {
    const std::string stationsPath = writeTempStationsCsv();

    IrelandRail rail;
    rail.loadStationsFromCSV(stationsPath);
    rail.buildAdjacencyByProximity(1);
    rail.buildLaplacian();

    assert(rail.getNetworkSize() == 3);
    assert(rail.getAdjacency().getRows() == 3);
    assert(rail.getAdjacency().getCols() == 3);
    assert(rail.isolatedStationCount() == 0);

    const int r = rail.connectivityRank();
    assert(r == 2);
    assert(rail.componentCount() == 1);
    assert(rail.cycleRank() >= 1);
    assert(rail.algebraicConnectivity() > 0.0);

    const auto fiedler = rail.fiedlerVector();
    assert(fiedler.size() == 3);
    const double norm = fiedler[0] * fiedler[0] + fiedler[1] * fiedler[1] + fiedler[2] * fiedler[2];
    assert(norm > 1e-12);

    std::remove(stationsPath.c_str());
}

} // namespace

int main() {
    std::cout << "=== Testing Rail Network ===\n";
    testLoadStationsAndBuildProximityNetwork();
    std::cout << "All rail network tests passed.\n";
    return 0;
}
