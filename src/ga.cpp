#include "ga.hpp"
#include "data.hpp"
#include "fitness.hpp"
#include <algorithm>
#include <numeric>
#include <queue>
#include <cmath> 
#include <random>

// Softmax helper
static std::vector<double> softmax(const std::vector<double>& xs, double temp){
    double m = *std::max_element(xs.begin(), xs.end());
    std::vector<double> e(xs.size());
    double s = 0.0;
    for (size_t i=0;i<xs.size();++i){ e[i] = std::exp((xs[i]-m)/temp); s+=e[i]; }
    for (auto& v : e) v /= (s>0 ? s : 1.0);
    return e;
}

static double eval(Individual& ind){
    ind.fitness = schedule_fitness(ind);
    return ind.fitness;
}

// A simple min-heap by fitness
struct MinCmp {
    bool operator()(const Individual& a, const Individual& b) const {
        return a.fitness > b.fitness; // min-heap
    }
};

static GAResult evolve_one(const GAParams& p, RNG& rng, const Individual* seedBest = nullptr){
    const int nA = (int)ACTIVITIES.size();
    const int nR = (int)ROOMS.size();
    const int nT = (int)TIMES.size();
    const int nF = (int)FACILITATORS.size();

    std::vector<Individual> pop;
    pop.reserve(p.popSize);
    if (seedBest){
        pop.push_back(*seedBest);
        for (int i=1;i<p.popSize;++i) pop.push_back(random_individual(nA,nR,nT,nF,rng));
    } else {
        for (int i=0;i<p.popSize;++i) pop.push_back(random_individual(nA,nR,nT,nF,rng));
    }
    for (auto& ind : pop) eval(ind);

    GAResult res;
    int g = 0;
    double avg100 = 0.0;
    bool recorded100 = false;

    if (p.useHeap){
        std::priority_queue<Individual,std::vector<Individual>,MinCmp> heap;
        for (auto& ind : pop) heap.push(ind);

        while (true){
            // snapshot stats
            std::vector<Individual> snapshot;
            snapshot.reserve(heap.size());
            auto heapCopy = heap;
            double sum=0.0; double best=-1e18;
            while (!heapCopy.empty()){
                auto x = heapCopy.top(); heapCopy.pop();
                sum += x.fitness; best = std::max(best, x.fitness);
                snapshot.push_back(std::move(x));
            }
            double avg = sum / snapshot.size();
            res.history.push_back({g, avg, best});
            if (g==100){ avg100 = avg; recorded100 = true; }

            if (g>=100 && recorded100){
                double imp = (avg - avg100) / (std::abs(avg100) > 1e-9 ? std::abs(avg100) : 1.0);
                if (imp < 0.01) break;
            }

            // one generation = N remove/replace cycles
            for (int i=0;i<p.popSize;++i){
                heap.pop();
                const auto& p1 = snapshot[rng.randint(0,(int)snapshot.size()-1)];
                const auto& p2 = snapshot[rng.randint(0,(int)snapshot.size()-1)];
                auto child = crossover_uniform(p1,p2,rng);
                mutate_individual(child, p.lambda, nR, nT, nF, rng);
                eval(child);
                heap.push(child);
            }
            ++g;
        }

        // Extract best
        while (!heap.empty()){
            const auto& x = heap.top();
            if (x.fitness > res.bestFitness){ res.bestFitness = x.fitness; res.best = x; }
            heap.pop();
        }
    } else {
        // softmax selection mode
        while (true){
            std::vector<double> fits(pop.size());
            std::transform(pop.begin(), pop.end(), fits.begin(), [](const Individual& i){ return i.fitness; });
            double sum = std::accumulate(fits.begin(), fits.end(), 0.0);
            double avg = sum / fits.size();
            double best = *std::max_element(fits.begin(), fits.end());
            res.history.push_back({g, avg, best});
            if (g==100){ avg100 = avg; recorded100 = true; }

            if (g>=100 && recorded100){
                double imp = (avg - avg100) / (std::abs(avg100) > 1e-9 ? std::abs(avg100) : 1.0);
                if (imp < 0.01) break;
            }

            auto w = softmax(fits, p.softmaxTemp);
            std::discrete_distribution<int> pick(w.begin(), w.end());

            std::vector<Individual> next; next.reserve(pop.size());
            for (size_t i=0;i<pop.size();++i){
                const auto& a = pop[pick(rng.gen)];
                const auto& b = pop[pick(rng.gen)];
                auto child = crossover_uniform(a,b,rng);
                mutate_individual(child, p.lambda, nR, nT, nF, rng);
                eval(child);
                next.push_back(std::move(child));
            }
            pop.swap(next);
            ++g;
        }
        for (auto& x : pop){
            if (x.fitness > res.bestFitness){ res.bestFitness = x.fitness; res.best = x; }
        }
    }

    return res;
}

// PUBLIC API — must match ga.hpp exactly (no namespace)
GAResult evolve(const GAParams& p0){
    RNG rng;
    GAParams p = p0;
    GAResult bestRun = evolve_one(p, rng, nullptr);

    if (!p.anneal) return bestRun;

    // Anneal: halve lambda while best improves
    double prevBest = bestRun.bestFitness;
    Individual seed = bestRun.best;

    while (true){
        p.lambda *= 0.5;
        auto r = evolve_one(p, rng, &seed);
        if (r.bestFitness > bestRun.bestFitness){
            bestRun = r;
            seed = r.best;
            if (r.bestFitness - prevBest < 1e-6) break;
            prevBest = r.bestFitness;
        } else {
            break;
        }
    }
    return bestRun;
}
