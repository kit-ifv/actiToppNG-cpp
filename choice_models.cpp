#include "choice_models.hpp"

#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>

struct Parameters {
    double intercept;
    double income_coefficient;
};