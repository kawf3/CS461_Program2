#include "fitness.hpp"
#include "data.hpp"
#include <unordered_map>
#include <string>
#include <cmath>
#include <algorithm> 

static double room_capacity_score(int need, int cap){
    if (cap < need) return -0.5;
    if (cap > need*6) return -0.4;
    if (cap > need*3) return -0.2;
    return +0.3;
}

double schedule_fitness(const Individual& ind){
    const auto& chrom = ind.chromosome;

    std::unordered_map<std::string,int> byRoomTime;
    std::vector<std::unordered_map<int,int>> byFacTime(FACILITATORS.size());
    std::vector<int> totalByFac(FACILITATORS.size(),0);

    auto keyRT = [](int roomIdx, int timeIdx){
        return std::to_string(roomIdx) + "#" + std::to_string(timeIdx);
    };

    for (const auto& g : chrom){
        byRoomTime[keyRT(g.room, g.time)]++;
        byFacTime[g.facilitator][g.time]++;
        totalByFac[g.facilitator]++;
    }

    double total = 0.0;

    for (const auto& g : chrom){
        const auto& act  = ACTIVITIES[g.activity];
        const auto& room = ROOMS[g.room];

        total += room_capacity_score(act.expected_enrollment, room.capacity);

        const auto& facName = FACILITATORS[g.facilitator];
        bool pref  = std::find(act.preferred.begin(), act.preferred.end(), facName) != act.preferred.end();
        bool other = std::find(act.other.begin(), act.other.end(), facName) != act.other.end();
        if (pref) total += 0.5;
        else if (other) total += 0.2;
        else total -= 0.1;

        if (byRoomTime[keyRT(g.room,g.time)] > 1) total -= 0.5;

        int c = byFacTime[g.facilitator].at(g.time);
        if (c == 1) total += 0.2;
        if (c > 1)  total -= 0.2;
    }

    for (size_t f=0; f<totalByFac.size(); ++f){
        int tot = totalByFac[f];
        if (tot > 4) total -= 0.5 * tot;
        if (tot >= 1 && tot <= 2){
            bool isTyler = (FACILITATORS[f] == "Tyler");
            if (!(isTyler && tot < 2)){
                total -= 0.4 * tot;
            }
        }
    }

    auto timeOf = [&](const std::string& name)->int{
        int idx = ACT_INDEX.at(name);
        return chrom[idx].time; 
    };
    auto roomNameOf = [&](const std::string& name)->std::string{
        int idx = ACT_INDEX.at(name);
        return ROOMS[ chrom[idx].room ].name;
    };

    auto slotDiff = [&](const std::string& a, const std::string& b)->int{
        return std::abs(timeOf(a) - timeOf(b));
    };

    {
        int dt = slotDiff("SLA100A","SLA100B");
        if (dt > 4) total += 0.5;  
        if (dt == 0) total -= 0.5;
    }
    {
        int dt = slotDiff("SLA191A","SLA191B");
        if (dt > 4) total += 0.5;  
        if (dt == 0) total -= 0.5;
    }

    auto rbPenaltyIfExactlyOneRB = [&](const std::string& x, const std::string& y){
        bool xr = isRomanOrBeach(roomNameOf(x));
        bool yr = isRomanOrBeach(roomNameOf(y));
        if (xr ^ yr) total -= 0.4;
    };

    auto handle101vs191 = [&](const std::string& a, const std::string& b){
        int dt = slotDiff(a,b);
        if (dt == 0) total -= 0.25;
        if (dt == 1){
            total += 0.5;                 
            rbPenaltyIfExactlyOneRB(a,b); 
        }
        if (dt == 2) total += 0.25;       
    };

    handle101vs191("SLA191A","SLA100A");
    handle101vs191("SLA191A","SLA100B");
    handle101vs191("SLA191B","SLA100A");
    handle101vs191("SLA191B","SLA100B");

    for (size_t f = 0; f < FACILITATORS.size(); ++f) {
        std::vector<std::pair<int,std::string>> slots;
        slots.reserve(totalByFac[f]);
        for (const auto& g : chrom) {
            if (g.facilitator == static_cast<int>(f)) {
                slots.emplace_back(g.time, ROOMS[g.room].name);
            }
        }
        if (slots.size() < 2) continue;
        std::sort(slots.begin(), slots.end(),
                  [](const auto& a, const auto& b){ return a.first < b.first; });
        for (size_t i=1; i<slots.size(); ++i) {
            int dt = std::abs(slots[i].first - slots[i-1].first);
            if (dt == 1) {
                total += 0.5;
                bool aRB = isRomanOrBeach(slots[i-1].second);
                bool bRB = isRomanOrBeach(slots[i].second);
                if (aRB ^ bRB) total -= 0.4;
            }
        }
    }

    return total;
}
