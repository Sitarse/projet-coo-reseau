#include "pg/model/Storage.hpp"

#include <sstream>
#include <stdexcept>

namespace pg {

Storage::Storage(std::string name) : Node(name) {}

NodeRole Storage::get_role() const {
    return NodeRole::Storage;
}

Power Storage::get_power() const {
    // Positive when supplying the grid (discharge), negative when absorbing (charge).
    return get_discharge_power() - get_charge_power();
}

// Battery

Battery::Battery(std::string name, Power max_power, Energy max_energy,
                 double efficiency, Energy initial_energy)
    : Storage(name) {
    if (max_power < Power(0.0)) {
        throw std::invalid_argument("Battery max power cannot be negative");
    }
    if (max_energy <= Energy(0.0)) {
        throw std::invalid_argument("Battery max energy must be positive");
    }
    if (efficiency <= 0.0 || efficiency > 1.0) {
        throw std::invalid_argument("Battery efficiency must be in (0, 1]");
    }
    if (initial_energy < Energy(0.0) || initial_energy > max_energy) {
        throw std::invalid_argument("Battery initial energy out of bounds");
    }

    this->max_power = max_power;
    this->max_energy = max_energy;
    this->efficiency = efficiency;
    this->initial_energy = initial_energy;
    this->energy = initial_energy;
    this->charge_power = Power(0.0);
    this->discharge_power = Power(0.0);
}

std::string Battery::get_type() const {
    return "battery";
}

Energy Battery::get_energy() const {
    return energy;
}

Energy Battery::get_max_energy() const {
    return max_energy;
}

Power Battery::get_charge_power() const {
    return charge_power;
}

Power Battery::get_discharge_power() const {
    return discharge_power;
}

Power Battery::get_max_charge_power(Duration duration) const {
    // Limit from remaining free capacity: (E_max - E(t)) / (eta * dt).
    Energy free_space = max_energy - energy;
    Power energy_limit = (free_space / duration) / efficiency;
    if (energy_limit < max_power) {
        return energy_limit;
    }
    return max_power;
}

Power Battery::get_max_discharge_power(Duration duration) const {
    // Limit from stored energy: (eta * E(t)) / dt.
    Power energy_limit = (energy * efficiency) / duration;
    if (energy_limit < max_power) {
        return energy_limit;
    }
    return max_power;
}

void Battery::set_charge_power(Power power, Duration duration) {
    // Charging and discharging cannot happen at the same time.
    discharge_power = Power(0.0);

    Power limit = get_max_charge_power(duration);
    if (power < Power(0.0)) {
        charge_power = Power(0.0);
    } else if (power > limit) {
        charge_power = limit;
    } else {
        charge_power = power;
    }
}

void Battery::set_discharge_power(Power power, Duration duration) {
    // Charging and discharging cannot happen at the same time.
    charge_power = Power(0.0);

    Power limit = get_max_discharge_power(duration);
    if (power < Power(0.0)) {
        discharge_power = Power(0.0);
    } else if (power > limit) {
        discharge_power = limit;
    } else {
        discharge_power = power;
    }
}

void Battery::start_step(const StepContext&) {
    charge_power = Power(0.0);
    discharge_power = Power(0.0);
}

void Battery::end_step(Duration duration) {
    // E(t + 1) = E(t) + eta * P_ch * dt - (P_dis * dt) / eta
    Energy added = (charge_power * duration) * efficiency;
    Energy removed = (discharge_power * duration) / efficiency;
    energy = energy + added - removed;

    // Keep energy inside [0, max_energy] in case of tiny floating-point rounding.
    if (energy < Energy(0.0)) {
        energy = Energy(0.0);
    } else if (energy > max_energy) {
        energy = max_energy;
    }
}

void Battery::reset() {
    energy = initial_energy;
    charge_power = Power(0.0);
    discharge_power = Power(0.0);
}

std::string Battery::get_details() const {
    double percent = (energy / max_energy) * 100.0;
    std::ostringstream out;
    out << "battery " << name << "\n"
        << "Energy: " << energy << " / " << max_energy << " (" << percent << "%)\n"
        << "Charge: " << charge_power << "\n"
        << "Discharge: " << discharge_power << "\n"
        << "Max power: " << max_power << "\n"
        << "Efficiency: " << efficiency;
    return out.str();
}

}
