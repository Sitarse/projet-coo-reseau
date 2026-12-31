#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/model/StepContext.hpp"

#include <cstddef>

namespace pg {

/** @brief Weather data for every step of the simulation. */
class Scenario {
private:
    DynamicArray<StepContext> steps; ///< One step context for each hour.

public:
    /**
     * @brief Adds one step at the end.
     *
     * @param step Time and weather data for this step.
     * @post get_size() is 1 bigger.
     */
    void add_step(const StepContext& step);

    /**
     * @brief Gets the number of steps.
     *
     * @return The number of steps.
     */
    std::size_t get_size() const;

    /**
     * @brief Checks if the scenario has no steps.
     *
     * @return True if get_size() == 0.
     */
    bool is_empty() const;

    /**
     * @brief Gets the context of one step.
     *
     * @param index Step index, starting at 0.
     * @return The step context.
     * @throws std::out_of_range If index >= get_size().
     */
    const StepContext& at(std::size_t index) const;
};

}
