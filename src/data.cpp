#include "data.hpp"
#include <algorithm>

const std::vector<std::string> TIMES = {
    "10 AM","11 AM","12 PM","1 PM","2 PM","3 PM"
};
const std::vector<int> TIME_IDS = {10,11,12,13,14,15};

const std::vector<std::string> FACILITATORS = {
    "Lock","Glen","Banks","Richards","Shaw","Singer","Uther","Tyler","Numen","Zeldin"
};

// Using 10 activities (exclude SLA451)
const std::vector<Activity> ACTIVITIES = {
    {"SLA100A",50, {"Glen","Lock","Banks","Zeldin"}, {"Numen","Richards"}},
    {"SLA100B",50, {"Glen","Lock","Banks","Zeldin"}, {"Numen","Richards"}},
    {"SLA191A",50, {"Glen","Lock","Banks","Zeldin"}, {"Numen","Richards"}},
    {"SLA191B",50, {"Glen","Lock","Banks","Zeldin"}, {"Numen","Richards"}},
    {"SLA201", 50, {"Glen","Banks","Zeldin","Shaw"}, {"Numen","Richards","Singer"}},
    {"SLA291", 50, {"Lock","Banks","Zeldin","Singer"},{"Numen","Richards","Shaw","Tyler"}},
    {"SLA303", 60, {"Glen","Zeldin","Banks"},         {"Numen","Singer","Shaw"}},
    {"SLA304", 25, {"Glen","Banks","Tyler"},          {"Numen","Singer","Shaw","Richards","Uther","Zeldin"}},
    {"SLA394", 20, {"Tyler","Singer"},                 {"Richards","Zeldin"}},
    {"SLA449", 60, {"Tyler","Singer","Shaw"},          {"Zeldin","Uther"}}
};

const std::vector<Room> ROOMS = {
    {"Slater 003",45},
    {"Roman 216",30},
    {"Loft 206",75},
    {"Roman 201",50},
    {"Loft 310",108},
    {"Beach 201",60},
    {"Beach 301",75},
    {"Logos 325",450},
    {"Frank 119",60}
};

static std::unordered_map<std::string,int> buildIndex(const std::vector<std::string>& xs) {
    std::unordered_map<std::string,int> m;
    for (int i=0;i<(int)xs.size();++i) m[xs[i]]=i;
    return m;
}
static std::unordered_map<std::string,int> buildActIndex(const std::vector<Activity>& xs) {
    std::unordered_map<std::string,int> m;
    for (int i=0;i<(int)xs.size();++i) m[xs[i].name]=i;
    return m;
}
static std::unordered_map<std::string,int> buildRoomIndex(const std::vector<Room>& xs) {
    std::unordered_map<std::string,int> m;
    for (int i=0;i<(int)xs.size();++i) m[xs[i].name]=i;
    return m;
}

const std::unordered_map<std::string,int> FAC_INDEX = buildIndex(FACILITATORS);
const std::unordered_map<std::string,int> ROOM_INDEX = buildRoomIndex(ROOMS);
const std::unordered_map<std::string,int> ACT_INDEX = buildActIndex(ACTIVITIES);

bool isRomanOrBeach(const std::string& r) {
    return r=="Roman 216" || r=="Roman 201" || r=="Beach 201" || r=="Beach 301";
}
