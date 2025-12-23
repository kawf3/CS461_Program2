#pragma once
#include <vector>
#include <random>
#include <string>

struct Gene {
    int activity;    
    int room;        
    int time;        
    int facilitator; 
};

struct Individual {
    std::vector<Gene> chromosome; 
    double fitness = 0.0;
};

struct RNG {
    std::mt19937 gen;
    RNG();
    int randint(int lo, int hi); 
    double rand01();             
};

Individual random_individual(int numActivities, int numRooms, int numTimes, int numFacs, RNG& rng);
void mutate_individual(Individual& ind, double lambda, int numRooms, int numTimes, int numFacs, RNG& rng);
Individual crossover_uniform(const Individual& a, const Individual& b, RNG& rng);
