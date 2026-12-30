#include "pg/model/ThermalPlants.hpp"

namespace pg {

    GasPlant::GasPlant(std::string name, Power max_power, double ramp,
                       double cost, double co2, Power initial_power)
        : DispatchableProducer(name, max_power, ramp, cost, co2, initial_power) {}

    std::string GasPlant::get_type() const {
        return "gas";
    }

    CoalPlant::CoalPlant(std::string name, Power max_power, double ramp,
                         double cost, double co2, Power initial_power)
        : DispatchableProducer(name, max_power, ramp, cost, co2, initial_power) {}

    std::string CoalPlant::get_type() const {
        return "coal";
    }

}