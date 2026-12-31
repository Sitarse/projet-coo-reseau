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

    DispatchableProducer::DispatchableProducer(std::string name, Power max_power, double ramp,
                                               double cost, double co2, Power initial_power)
        : Producer(name, max_power) {
        if (ramp < 0.0 || cost < 0.0 || co2 < 0.0) {
            throw std::invalid_argument("Thermal parameters cannot be negative");
        }
        if (initial_power < Power(0.0) || initial_power > max_power) {
            throw std::invalid_argument("Initial power must be between 0 and max power");
        }

        this->ramp = ramp;
        this->cost = cost;
        this->co2 = co2;
        this->initial_power = initial_power;
        this->previous_power = initial_power;
    }

    double DispatchableProducer::get_ramp() const {
        return ramp;
    }

    double DispatchableProducer::get_cost_rate() const {
        return cost;
    }

    double DispatchableProducer::get_co2_rate() const {
        return co2;
    }

    Power DispatchableProducer::get_previous_power() const {
        return previous_power;
    }

    Power DispatchableProducer::get_min_power(Duration dt) const {
        Power delta(ramp * dt.get_value());
        Power min_p = previous_power - delta;
        if (min_p < Power(0.0)) {
            min_p = Power(0.0);
        }
        return min_p;
    }

    Power DispatchableProducer::get_max_step_power(Duration dt) const {
        Power delta(ramp * dt.get_value());
        Power max_p = previous_power + delta;
        if (max_p > max_power) {
            max_p = max_power;
        }
        return max_p;
    }

    void DispatchableProducer::set_power(Power target, Duration dt) {
        Power min_p = get_min_power(dt);
        Power max_p = get_max_step_power(dt);
        if (target < min_p) {
            target = min_p;
        }
        if (target > max_p) {
            target = max_p;
        }
        power = target;
    }

    Cost DispatchableProducer::get_cost(Duration dt) const {
        Energy e = power * dt;
        return Cost(cost * e.get_value());
    }

    Emission DispatchableProducer::get_emissions(Duration dt) const {
        Energy e = power * dt;
        return Emission(co2 * e.get_value());
    }

    bool DispatchableProducer::is_renewable() const {
        return false;
    }

    NodeRole DispatchableProducer::get_role() const {
        return NodeRole::Thermal;
    }

    std::string DispatchableProducer::get_details() const {
        std::ostringstream os;
        os << get_type() << " " << name << "\n"
           << "Power: " << power << " (max " << max_power << ", ramp " << ramp << " MW/h)";
        return os.str();
    }

    void DispatchableProducer::start_step(const StepContext& step) {
        set_power(previous_power, step.duration);
    }

    void DispatchableProducer::end_step(Duration) {
        previous_power = power;
    }

    void DispatchableProducer::reset() {
        previous_power = initial_power;
        power = Power(0.0);
    }
}