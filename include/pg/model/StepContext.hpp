#pragma once

#include "pg/core/Quantity.hpp"

#include <cstddef>

namespace pg {

/** @brief Time and weather of one step. */
struct StepContext {
    std::size_t step = 0;              ///< Step number, 0 to 167.
    int hour = 0;                      ///< Hour of the day, 0 to 23.
    int day = 0;                       ///< 0 is Monday, 6 is Sunday.
    double clouds = 0.0;               ///< Clouds, from 0 to 1.
    double wind_speed = 0.0;           ///< Wind speed in m/s.
    Duration duration = Duration(1.0); ///< Time of one step, 1 h by default.
};

}
