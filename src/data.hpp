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

extern const std::vector<std::string> TIMES; 
extern const std::vector<int> TIME_IDS;      
extern const std::vector<std::string> FACILITATORS;
extern const std::vector<Activity> ACTIVITIES; 
extern const std::vector<Room> ROOMS;

extern const std::unordered_map<std::string, int> FAC_INDEX; 
extern const std::unordered_map<std::string, int> ROOM_INDEX;
extern const std::unordered_map<std::string, int> ACT_INDEX; 

bool isRomanOrBeach(const std::string& roomName);
