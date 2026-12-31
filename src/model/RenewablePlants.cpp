#include "pg/model/RenewablePlants.hpp"

#include <cmath>

namespace pg {

    SolarPlant::SolarPlant(std::string name, Power max_power) : RenewableProducer(name, max_power) {}

    std::string SolarPlant::get_type() const {
        return "solar";
    }

    Power SolarPlant::calculate_power(const StepContext& step) const {
        double pi = std::acos(-1.0);
        double sun = std::sin(pi * (step.hour - 6) / 12.0);

        if (sun <= 0.0) {
            return Power(0.0);
        }

        return max_power * sun *(1.0 - step.clouds);
    }

    WindTurbine::WindTurbine(std::string name, Power max_power) : RenewableProducer(name, max_power) {}

    std::string WindTurbine::get_type() const {
        return "wind";
    }

    Power WindTurbine::calculate_power(const StepContext& step) const {
        double v = step.wind_speed;
        
        if (v < 3.0 || v > 25.0) {
            return Power(0.0);
        }

        if (v >= 12.0) {
            return max_power;
        }

        double ratio = (v - 3.0) / 9.0;
        return max_power * (ratio * ratio * ratio);
    }
}