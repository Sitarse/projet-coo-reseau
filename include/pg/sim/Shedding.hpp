#pragma once

#include "pg/core/Quantity.hpp"
#include "pg/model/Grid.hpp"

namespace pg {

/** @brief Rule to cut power on consumers when production is too low. */
class Shedding {
public:
    /** @brief Virtual destructor. */
    virtual ~Shedding() = default;

    /**
     * @brief Cuts power on consumers to cover a deficit.
     *
     * @param grid The grid with all consumers.
     * @param missing_power Power missing on the grid.
     * @return Total power cut on consumers.
     */
    virtual Power apply(Grid& grid, Power missing_power) const = 0;
};

/** @brief Cuts consumers with the highest priority number first (3 before 2 before 1). */
class PriorityShedding : public Shedding {
public:
    /**
     * @brief Cuts consumers by decreasing priority, then by file order.
     *
     * @param grid The grid with all consumers.
     * @param missing_power Power missing on the grid.
     * @return Total power cut on consumers.
     */
    Power apply(Grid& grid, Power missing_power) const override;
};

}
