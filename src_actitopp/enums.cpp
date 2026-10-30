//
// Created by fi7528 on 30.10.2026.
//

#include <iostream>
#include <mutex>
#include <ostream>

enum class Employment {
    WORKS, STUDENT
};


enum class ActivityType : std::uint8_t {
    EDUCATION,
    HOME,
    LEISURE,
    SHOPPING,
    TRANSPORT,
    WORK
};

constexpr int defaultActivityTime(ActivityType type) {
    switch (type) {
        case ActivityType::EDUCATION: return 340;
        case ActivityType::LEISURE:   return 130;
        case ActivityType::SHOPPING:  return 41;
        case ActivityType::TRANSPORT: return 15;
        case ActivityType::WORK:      return 472;
        default:                      return 278;
    }
}
class Agent {
    int ageGroupCode = -1;
    int employmentCode = -1;
    int help = 1;

public:
    [[nodiscard]] int destination() const noexcept { return ageGroupCode; }

    void setDestination(const int value) noexcept { ageGroupCode = value; }
};



int main() {

}
