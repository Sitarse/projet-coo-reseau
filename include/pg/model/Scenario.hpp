#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/model/StepContext.hpp"

#include <cstddef>

namespace pg {

/** @brief Weather of all the hours. */
class Scenario {
private:
    DynamicArray<StepContext> steps; ///< One step for each hour.

public:
    /**
     * @brief Adds one step at the end.
     *
     * @param step The step to add.
     * @post get_size() is 1 bigger.
     */
    void add_step(const StepContext& step);

    /**
     * @brief Gets the number of steps.
     *
     * @return The size.
     */
    int get_size() const;

    /**
     * @brief Is there no step?
     *
     * @return True if get_size() == 0.
     */
    bool is_empty() const;

    /**
     * @brief Gets one step.
     *
     * @param index Position, starting at 0.
     * @return The step.
     * @throws std::out_of_range If index < 0 or index >= get_size().
     */
    const StepContext& at(int index) const;
};

}
