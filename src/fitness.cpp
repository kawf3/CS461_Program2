#include "fitness.hpp"
#include "data.hpp"
#include <unordered_map>
#include <string>
#include <cmath>
#include <algorithm> // std::find, std::sort

static double room_capacity_score(int need, int cap){
    if (cap < need) return -0.5;
    if (cap > need*6) return -0.4;
    if (cap > need*3) return -0.2;
    return +0.3;
}

double schedule_fitness(const Individual& ind){
    const auto& chrom = ind.chromosome;

    // Maps for collisions and facilitator loads
    std::unordered_map<std::string,int> byRoomTime;
    std::vector<std::unordered_map<int,int>> byFacTime(FACILITATORS.size());
    std::vector<int> totalByFac(FACILITATORS.size(),0);

    auto keyRT = [](int roomIdx, int timeIdx){
        return std::to_string(roomIdx) + "#" + std::to_string(timeIdx);
    };

    // Prepass: counts
    for (const auto& g : chrom){
        byRoomTime[keyRT(g.room, g.time)]++;
        byFacTime[g.facilitator][g.time]++;
        totalByFac[g.facilitator]++;
    }

    double total = 0.0;

    // Base per-activity terms
    for (const auto& g : chrom){
        const auto& act  = ACTIVITIES[g.activity];
        const auto& room = ROOMS[g.room];

        // Room capacity
        total += room_capacity_score(act.expected_enrollment, room.capacity);

        // Facilitator match
        const auto& facName = FACILITATORS[g.facilitator];
        bool pref  = std::find(act.preferred.begin(), act.preferred.end(), facName) != act.preferred.end();
        bool other = std::find(act.other.begin(), act.other.end(), facName) != act.other.end();
        if (pref) total += 0.5;
        else if (other) total += 0.2;
        else total -= 0.1;

        // Room/time collision
        if (byRoomTime[keyRT(g.room,g.time)] > 1) total -= 0.5;

        // Facilitator per-slot rule
        int c = byFacTime[g.facilitator].at(g.time);
        if (c == 1) total += 0.2;
        if (c > 1)  total -= 0.2;
    }

    // Facilitator daily totals
    for (size_t f=0; f<totalByFac.size(); ++f){
        int tot = totalByFac[f];
        // >4 activities total → −0.5 applied per activity the facilitator oversees
        if (tot > 4) total -= 0.5 * tot;
        // 1–2 total → −0.4 per activity, except Tyler exempt if total < 2
        if (tot >= 1 && tot <= 2){
            bool isTyler = (FACILITATORS[f] == "Tyler");
            if (!(isTyler && tot < 2)){
                total -= 0.4 * tot;
            }
        }
    }

    // Activity-specific adjustments
    auto timeOf = [&](const std::string& name)->int{
        int idx = ACT_INDEX.at(name);
        return chrom[idx].time; // index 0..5
    };
    auto roomNameOf = [&](const std::string& name)->std::string{
        int idx = ACT_INDEX.at(name);
        return ROOMS[ chrom[idx].room ].name;
    };

    // Helpers for pairs
    auto slotDiff = [&](const std::string& a, const std::string& b)->int{
        return std::abs(timeOf(a) - timeOf(b));
    };

    // SLA100 A/B (strictly more than 4 hours apart)
    {
        int dt = slotDiff("SLA100A","SLA100B");
        if (dt > 4) total += 0.5;  // changed from >= 4 to > 4
        if (dt == 0) total -= 0.5;
    }
    // SLA191 A/B (strictly more than 4 hours apart)
    {
        int dt = slotDiff("SLA191A","SLA191B");
        if (dt > 4) total += 0.5;  // changed from >= 4 to > 4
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
            total += 0.5;                 // consecutive bonus
            rbPenaltyIfExactlyOneRB(a,b); // distance penalty if exactly one in Roman/Beach
        }
        if (dt == 2) total += 0.25;       // one-hour-gap bonus
    };

    handle101vs191("SLA191A","SLA100A");
    handle101vs191("SLA191A","SLA100B");
    handle101vs191("SLA191B","SLA100A");
    handle101vs191("SLA191B","SLA100B");

    // Facilitator consecutive-slot adjustments (same rules as 101/191 consecutive)
    for (size_t f = 0; f < FACILITATORS.size(); ++f) {
        // collect (time, roomName) for this facilitator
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
