#include "ga.hpp"
#include "io.hpp"
#include "data.hpp"
#include <iostream>
#include <string>

int main(int argc, char** argv){
    GAParams p;
    // simple flags: --heap/--softmax, --pop N, --gens N, --lambda X, --anneal
    for (int i=1;i<argc;++i){
        std::string a = argv[i];
        if (a=="--heap") p.useHeap = true;
        else if (a=="--softmax") p.useHeap = false;
        else if (a=="--anneal") p.anneal = true;
        else if (a=="--pop" && i+1<argc) p.popSize = std::stoi(argv[++i]);
        else if (a=="--gens" && i+1<argc) p.maxGens = std::stoi(argv[++i]);
        else if (a=="--lambda" && i+1<argc) p.lambda = std::stod(argv[++i]);
        else if (a=="--temp" && i+1<argc) p.softmaxTemp = std::stod(argv[++i]);
    }

    auto res = evolve(p);
    std::cout << "Best fitness: " << res.bestFitness << "\n";
    write_schedule("out/best_schedule.txt", res.best, res.bestFitness);
    write_history("out/history.csv", res.history);
    std::cout << "Wrote out/best_schedule.txt and out/history.csv\n";
    return 0;
}
