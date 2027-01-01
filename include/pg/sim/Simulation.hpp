#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/core/Quantity.hpp"
#include "pg/model/Grid.hpp"
#include "pg/model/Scenario.hpp"
#include "pg/sim/Shedding.hpp"
#include "pg/sim/Strategy.hpp"

namespace pg {

    /** @brief Data of one hour of the simulation. */
    struct StepResult {
        int step = 0;      ///< Hour number, 0 to 167.
        Power demand;      ///< Total demand.
        Power renewable;   ///< Renewable power used.
        Power thermal;     ///< Gas and coal power.
        Power charge;      ///< Battery charge power.
        Power discharge;   ///< Battery discharge power.
        Power shed;        ///< Power cut on consumers.
        Power curtailed;   ///< Renewable power wasted.
        Power surplus;     ///< Extra power left at the root.
        Cost cost;         ///< Cost of this hour.
        Emission co2;      ///< CO2 of this hour.
        int overloads = 0; ///< Number of overloaded lines.
    };

    /** @brief Runs the grid hour by hour. */
    class Simulation {
        private:
            Grid* grid;         ///< The grid.
            Scenario scenario;  ///< Weather of each hour.
            Strategy* strategy; ///< Strategy used now.
            Shedding* shedding; ///< Rule used to cut consumers.
            int current_step;   ///< Next hour to run.

            // Do not allow copying a simulation
            Simulation(const Simulation&);
            Simulation& operator=(const Simulation&);

        public:
            /**
             * @brief Makes a simulation.
             *
             * @param grid The grid.
             * @param scenario Weather of all hours.
             * @param strategy Strategy to use (Simulation deletes it).
             * @param shedding Shedding rule (Simulation deletes it).
             * @throws std::invalid_argument If a pointer is null.
             */
            Simulation(Grid* grid, const Scenario& scenario, Strategy* strategy, Shedding* shedding);

            /** @brief Deletes the strategy and the shedding rule. */
            ~Simulation();

            /**
             * @brief Is the simulation done?
             *
             * @return True if all hours ran.
             */
            bool is_finished() const;

            /**
             * @brief Gets the next hour number.
             *
             * @return Hour number, starting at 0.
             */
            int get_current_step() const;

            /**
             * @brief Gets the current strategy.
             *
             * @return The strategy.
             */
            const Strategy* get_strategy() const;

            /**
             * @brief Changes the strategy during the run.
             *
             * @param new_strategy New strategy (Simulation deletes it).
             * @throws std::invalid_argument If new_strategy is null.
             */
            void set_strategy(Strategy* new_strategy);

            /** @brief Resets the grid and goes back to hour 0. */
            void reset();

            /**
             * @brief Runs one hour.
             *
             * @return The results of this hour.
             * @throws std::out_of_range If the simulation is already done.
             */
            StepResult step();

            /**
             * @brief Runs all the remaining hours.
             *
             * @return One result for each hour.
             */
            DynamicArray<StepResult> run_all();
    };
}
