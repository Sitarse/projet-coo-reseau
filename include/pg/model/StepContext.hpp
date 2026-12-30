#pragma once

#include "pg/core/Quantity.hpp"

#include <cstddef>

namespace pg {

struct StepContext {
    std::size_t step = 0;
    int hour = 0;
    int day = 0;
    double clouds = 0.0;
    double wind_speed = 0.0;
    Duration duration = Duration(1.0);
};

}