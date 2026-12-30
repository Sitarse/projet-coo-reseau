#pragma once

#include "pg/core/Quantity.hpp"
#include "pg/model/StepContext.hpp"
#include <string>

namespace pg {

    enum class NodeRole {
        Junction,
        Renewable,
        Thermal,
        Consumer,
        Storage
    };

    class Node {
        protected:
            std::string name;
            int file_order;

        public:
            explicit Node(std::string name, int file_order = 0);
            virtual ~Node() = default;

            const std::string& get_name() const;

            int get_file_order() const;
            void set_file_order(int file_order);

            virtual std::string get_type() const = 0;
            virtual NodeRole get_role() const = 0;
            virtual Power get_power() const = 0;
            virtual std::string get_details() const = 0;

            virtual void start_step(const StepContext& context) = 0;
            virtual void end_step(Duration duration) = 0;

            virtual void reset() = 0;
    };
}
