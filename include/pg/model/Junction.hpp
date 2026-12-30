#pragma once

#include "pg/model/Node.hpp"

namespace pg {

    class Junction : public Node {
        public:
            explicit Junction(std::string name);
            
            std::string get_type() const override;
            NodeRole get_role() const override;
            Power get_power() const override;
            void start_step(const StepContext& context) override;
            void end_step(Duration duration) override;
            void reset() override;
            std::string get_details() const override;
    };
}
