#pragma once
#include "model.hpp"
#include <vector>
#include <tuple>

struct GAParams {
    int popSize = 500;
    int maxGens = 140;     
    double lambda = 0.01;  
    bool useHeap = true;   
    double softmaxTemp = 1.0;
    bool anneal = false;   
};

struct GAResult {
    Individual best;
    double bestFitness = 0.0;
    std::vector<std::tuple<int,double,double>> history; 
};

GAResult evolve(const GAParams& p);
