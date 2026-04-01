#ifndef IO_HPP
#define IO_HPP

#include "RailNetwork.hpp"

#include <string>
#include <vector>

bool fileExists(const std::string& path);
std::vector<Edge> readEdgesCsv(const std::string& path);

#endif
