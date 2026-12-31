#pragma once

#include "pg/core/Quantity.hpp"
#include "pg/model/StepContext.hpp"
#include <string>

namespace pg {

    /** @brief The kind of node. The screen and the report use it. */
    enum class NodeRole {
        Junction,  ///< Only links lines.
        Renewable, ///< Solar or wind.
        Thermal,   ///< Gas or coal.
        Consumer,  ///< Uses power.
        Storage    ///< Battery.
    };

    /** @brief Base class of everything in the grid. */
    class Node {
        
        protected:
            std::string name; ///< Name in the file.
            int file_order;   ///< Position in the file.

        public:
            /**
             * @brief Makes a node.
             *
             * @param name Name in the file.
             * @param file_order Position in the file.
             * @throws std::invalid_argument If the name is empty.
             */
            explicit Node(std::string name, int file_order = 0);

            /** @brief Virtual, so we can delete any node with a Node pointer. */
            virtual ~Node() = default;

            /**
             * @brief Gets the name.
             *
             * @return The name, like G1.
             */
            const std::string& get_name() const;

            /**
             * @brief Gets the position in the file.
             *
             * @return The position. We use it when two consumers have the same priority.
             */
            int get_file_order() const;

            /**
             * @brief Changes the position.
             *
             * @param file_order The new position.
             */
            void set_file_order(int file_order);

            /**
             * @brief Gets the type name used in the file.
             *
             * @return Text like "solar", "gas" or "house".
             */
            virtual std::string get_type() const = 0;

            /**
             * @brief Gets the kind of node.
             *
             * @return The kind.
             */
            virtual NodeRole get_role() const = 0;

            /**
             * @brief Power this node gives to the grid now.
             *
             * @return > 0 if it gives power, < 0 if it takes power.
             */
            virtual Power get_power() const = 0;

            /**
             * @brief Short text about the node, for the screen.
             *
             * @return Its name and state.
             */
            virtual std::string get_details() const = 0;

            /**
             * @brief Starts a step. It reads the weather and computes the demand.
             *
             * @param step Time and weather of the step.
             * @post Solar and wind give all they can. Gas and coal keep the last power. Consumers
             *     have a new demand and nothing is cut. Batteries do nothing.
             */
            virtual void start_step(const StepContext& step) = 0;

            /**
             * @brief Ends a step and saves the changes, like the battery level.
             *
             * @param duration Time of one step.
             * @pre duration > 0.
             */
            virtual void end_step(Duration duration) = 0;

            /** @brief Goes back to the start. */
            virtual void reset() = 0;
    };
}
