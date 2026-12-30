#include "pg/model/Consumer.hpp"

#include <cmath>
#include <sstream>
#include <stdexcept>

namespace pg {

Consumer::Consumer(std::string name, Power base_demand, int priority)
    : Node(name) {
    if (base_demand < Power(0.0)) {
        throw std::invalid_argument("Consumer base demand cannot be negative");
    }
    if (priority < 1) {
        throw std::invalid_argument("Consumer priority must be at least 1");
    }
    this->base_demand = base_demand;
    this->priority = priority;
    this->demand = Power(0.0);
    this->shed_power = Power(0.0);
}

Power Consumer::get_base_demand() const {
    return base_demand;
}

int Consumer::get_priority() const {
    return priority;
}

Power Consumer::get_demand() const {
    return demand;
}

Power Consumer::get_shed_power() const {
    return shed_power;
}

Power Consumer::get_served_demand() const {
    return demand - shed_power;
}

void Consumer::set_shed_power(Power power) {
    if (power < Power(0.0)) {
        shed_power = Power(0.0);
    } else if (power > demand) {
        shed_power = demand;
    } else {
        shed_power = power;
    }
}

NodeRole Consumer::get_role() const {
    return NodeRole::Consumer;
}

Power Consumer::get_power() const {
    // Negative because a consumer draws power from the grid.
    return -get_served_demand();
}

void Consumer::start_step(const StepContext& context) {
    demand = compute_demand(context);
    shed_power = Power(0.0);
}

void Consumer::end_step(Duration) {}

void Consumer::reset() {
    demand = Power(0.0);
    shed_power = Power(0.0);
}

std::string Consumer::get_details() const {
    std::ostringstream out;
    out << get_type() << " " << name << "\n"
        << "Priority: " << priority << "\n"
        << "Base demand: " << base_demand << "\n"
        << "Demand: " << demand << "\n"
        << "Shed: " << shed_power << "\n"
        << "Served: " << get_served_demand();
    return out.str();
}

// ResidentialDistrict

ResidentialDistrict::ResidentialDistrict(std::string name, Power base_demand, int priority)
    : Consumer(name, base_demand, priority) {}

std::string ResidentialDistrict::get_type() const {
    return "house";
}

Power ResidentialDistrict::compute_demand(const StepContext& context) const {
    const double pi = 3.14159265358979323846;
    double angle = (2.0 * pi * (context.hour - 19)) / 24.0;
    double factor = 0.7 + 0.3 * std::cos(angle);
    return base_demand * factor;
}

// Factory

Factory::Factory(std::string name, Power base_demand, int priority)
    : Consumer(name, base_demand, priority) {}

std::string Factory::get_type() const {
    return "factory";
}

Power Factory::compute_demand(const StepContext& context) const {
    // Full load on weekdays (day 0 to 4) between 6h and 22h, 30% otherwise.
    if (context.day < 5 && context.hour >= 6 && context.hour < 22) {
        return base_demand;
    }
    return base_demand * 0.3;
}

// Hospital

Hospital::Hospital(std::string name, Power base_demand, int priority)
    : Consumer(name, base_demand, priority) {}

std::string Hospital::get_type() const {
    return "hospital";
}

Power Hospital::compute_demand(const StepContext&) const {
    return base_demand;
}

}
