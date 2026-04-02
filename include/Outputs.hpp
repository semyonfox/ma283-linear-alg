#ifndef OUTPUTS_HPP
#define OUTPUTS_HPP

#include "Analysis.hpp"
#include "RailNetwork.hpp"

#include <string>
#include <vector>

void printMetrics(const DatasetMetrics& m);
void writeMetricsCsv(const std::string& path, const std::vector<DatasetMetrics>& allMetrics);
void writeComponentMetricsCsv(const std::string& path, const std::vector<DatasetMetrics>& componentMetrics);
void writeClustersCsv(const std::string& path, const std::string& datasetName, const IrelandRail& rail);

#endif
