#pragma once
#include <vector>
#include <random>
#include <string>

struct Gene {
    int activity;    // index into ACTIVITIES
    int room;        // index into ROOMS
    int time;        // index into TIMES (0..5)
    int facilitator; // index into FACILITATORS
};

struct Individual {
    std::vector<Gene> chromosome; // size = num activities
    double fitness = 0.0;
};

struct RNG {
    std::mt19937 gen;
    RNG();
    int randint(int lo, int hi); // inclusive lo..hi
    double rand01();             // [0,1)
};

Individual random_individual(int numActivities, int numRooms, int numTimes, int numFacs, RNG& rng);
void mutate_individual(Individual& ind, double lambda, int numRooms, int numTimes, int numFacs, RNG& rng);
Individual crossover_uniform(const Individual& a, const Individual& b, RNG& rng);
