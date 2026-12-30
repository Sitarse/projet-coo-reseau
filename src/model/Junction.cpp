#include "pg/model/Junction.hpp"

namespace pg {

    Junction::Junction(std::string name) : Node(name) {}

    std::string Junction::get_type() const {
        return "junction";
    }

    NodeRole Junction::get_role() const {
        return NodeRole::Junction;
    }

    Power Junction::get_power() const {
        return Power(0.0);
    }

    void Junction::start_step(const StepContext&) {}

    void Junction::end_step(Duration) {}

    void Junction::reset() {}

    std::string Junction::get_details() const {
        return "Junction " + name + "\nNet power: 0 MW";
    }

}