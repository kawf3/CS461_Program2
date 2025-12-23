#pragma once
#include "ga.hpp"
#include <string>

void write_schedule(const std::string& path, const Individual& ind, double fitness);
void write_history(const std::string& path, const std::vector<std::tuple<int,double,double>>& hist);
