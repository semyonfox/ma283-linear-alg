#include "IO.hpp"

#include <fstream>
#include <stdexcept>

bool fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

std::vector<Edge> readEdgesCsv(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("failed to open edges file: " + path);
    }

    std::vector<Edge> parsed;
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        std::size_t p1 = line.find(',');
        std::size_t p2 = (p1 == std::string::npos) ? std::string::npos : line.find(',', p1 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos) {
            continue;
        }
        Edge edge;
        edge.src = std::stoi(line.substr(0, p1));
        edge.dst = std::stoi(line.substr(p1 + 1, p2 - p1 - 1));
        edge.weight = std::stod(line.substr(p2 + 1));
        parsed.push_back(edge);
    }
    return parsed;
}
