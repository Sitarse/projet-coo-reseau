#include "pg/model/Producer.hpp"

#include <sstream>
#include <stdexcept>

namespace pg {

    Producer::Producer(std::string name, Power max_power) : Node(name) {
        if (max_power.get_value() < 0.0) {
            throw std::invalid_argument("Max power cannot be negative");
        }
        
        this->max_power = max_power;
    }

    Power Producer::get_max_power() const {
        return max_power;
    }

    Power Producer::get_power() const {
        return power;
    }

    Cost Producer::get_cost(Duration) const {
        return Cost(0.0);
    }

    Emission Producer::get_emissions(Duration) const {
        return Emission(0.0);
    }

    RenewableProducer::RenewableProducer(std::string name, Power max_power)
        : Producer(name, max_power) {}

    Power RenewableProducer::get_available() const {
        return available;
    }

    Power RenewableProducer::get_wasted() const {
        return available - power;
    }

    bool RenewableProducer::is_renewable() const {
        return true;
    }

    NodeRole RenewableProducer::get_role() const {
        return NodeRole::Renewable;
    }

    void RenewableProducer::set_power(Power target) {
        if (target < Power(0.0)) {
            target = Power(0.0);
        }

        if (target > available) {
            target = available;
        }

        power = target;
    }

    void RenewableProducer::start_step(const StepContext& step) {
        Power raw = calculate_power(step);

        if (raw < Power(0.0)) {
            raw = Power(0.0);
        }
        if (raw > max_power) {
            raw = max_power;
        }
        
        available = raw;
        power = available;
    }

    void RenewableProducer::end_step(Duration) {}

    void RenewableProducer::reset() {
        available = Power(0.0);
        power = Power(0.0);
    }

    std::string RenewableProducer::get_details() const {
        std::ostringstream os;
        os << get_type() << " " << name << "\n"
           << "Power: " << power << " / " << available
           << " (max " << max_power << ")";
        return os.str();
    }
}