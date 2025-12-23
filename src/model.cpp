#include "model.hpp"
#include <random>  // ensure we have this; MSVC is strict
#include <chrono>  // (optional, you can remove if unused)

RNG::RNG() : gen(std::mt19937{ std::random_device{}() }) {}
int RNG::randint(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo,hi);
    return d(gen);
}
double RNG::rand01() {
    std::uniform_real_distribution<double> d(0.0,1.0);
    return d(gen);
}

Individual random_individual(int nA, int nR, int nT, int nF, RNG& rng){
    Individual ind;
    ind.chromosome.resize(nA);
    for (int i=0;i<nA;++i){
        ind.chromosome[i] = Gene{
            i,
            rng.randint(0,nR-1),
            rng.randint(0,nT-1),
            rng.randint(0,nF-1)
        };
    }
    return ind;
}

void mutate_individual(Individual& ind, double lambda, int nR, int nT, int nF, RNG& rng){
    for (auto& g : ind.chromosome){
        if (rng.rand01() < lambda){
            g.room = rng.randint(0,nR-1);
            g.time = rng.randint(0,nT-1);
            g.facilitator = rng.randint(0,nF-1);
        }
    }
}

Individual crossover_uniform(const Individual& a, const Individual& b, RNG& rng){
    Individual c;
    c.chromosome.resize(a.chromosome.size());
    for (size_t i=0;i<c.chromosome.size();++i){
        c.chromosome[i] = (rng.rand01() < 0.5) ? a.chromosome[i] : b.chromosome[i];
    }
    return c;
}
