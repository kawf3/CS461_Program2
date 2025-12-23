#include "io.hpp"
#include "data.hpp"
#include <fstream>
#include <iomanip>
#include <filesystem>

void write_schedule(const std::string& path, const Individual& ind, double fitness){
    std::filesystem::create_directories("out");
    std::ofstream f(path);
    f << "Best fitness: " << std::fixed << std::setprecision(3) << fitness << "\n\n";
    f << "Activity | Time | Room | Facilitator\n";
    for (const auto& g : ind.chromosome){
        const auto& aName = ACTIVITIES[g.activity].name;
        const auto& room  = ROOMS[g.room].name;
        const auto& timeS = TIMES[g.time];
        const auto& fac   = FACILITATORS[g.facilitator];
        f << aName << " | " << timeS << " | " << room << " | " << fac << "\n";
    }
}

void write_history(const std::string& path, const std::vector<std::tuple<int,double,double>>& hist){
    std::filesystem::create_directories("out");
    std::ofstream f(path);
    f << "generation,avg,best\n";
    for (auto [g, avg, best] : hist){
        f << g << "," << avg << "," << best << "\n";
    }
}
