#pragma once

#include <array>
#include <string>
#include <vector>

struct Slot {
    std::string time;
    std::string day;
    std::string date;
    int room;
};

struct Doctor {
    std::string name;
    std::array<Slot, 3> slots;
};

class Directory {
public:
    static const std::vector<std::string>& cities();
    static const std::vector<std::string>& specialties();
    static std::vector<Doctor> doctors(const std::string& city, const std::string& specialty);
};
