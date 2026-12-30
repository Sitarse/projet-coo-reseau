#pragma once

#include "pg/model/Node.hpp"

namespace pg {

    /**
     * @brief A point where lines meet.
     *
     * @invariant get_power() == 0.
     */
    class Junction : public Node {
        public:
            /**
             * @brief Makes a junction.
             *
             * @param name Name in the file.
             * @throws std::invalid_argument If the name is empty.
             */
            explicit Junction(std::string name);

            std::string get_type() const override;
            NodeRole get_role() const override;
            Power get_power() const override;
            void start_step(const StepContext& step) override;
            void end_step(Duration duration) override;
            void reset() override;
            std::string get_details() const override;
    };
}
