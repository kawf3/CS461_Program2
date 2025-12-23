#pragma once
#include <string>
#include <vector>
#include <unordered_map>

struct Activity {
    std::string name;
    int expected_enrollment;
    std::vector<std::string> preferred;
    std::vector<std::string> other;
};

struct Room {
    std::string name;
    int capacity;
};

extern const std::vector<std::string> TIMES; // {10,11,12,13,14,15} as strings "10 AM"...
extern const std::vector<int> TIME_IDS;      // {10,11,12,13,14,15}
extern const std::vector<std::string> FACILITATORS;
extern const std::vector<Activity> ACTIVITIES; // 10 activities (exclude SLA451)
extern const std::vector<Room> ROOMS;

extern const std::unordered_map<std::string, int> FAC_INDEX; // name->index
extern const std::unordered_map<std::string, int> ROOM_INDEX;// name->index
extern const std::unordered_map<std::string, int> ACT_INDEX; // name->index

bool isRomanOrBeach(const std::string& roomName);
