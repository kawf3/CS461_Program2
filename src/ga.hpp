#pragma once
#include "model.hpp"
#include <vector>
#include <tuple>

struct GAParams {
    int popSize = 500;
    int maxGens = 140;     // run at least 100; stop by rule
    double lambda = 0.01;  // initial mutation rate
    bool useHeap = true;   // default: heap selection
    double softmaxTemp = 1.0;
    bool anneal = false;   // halve lambda while improving
};

struct GAResult {
    Individual best;
    double bestFitness = 0.0;
    std::vector<std::tuple<int,double,double>> history; // (gen, avg, best)
};

GAResult evolve(const GAParams& p);
