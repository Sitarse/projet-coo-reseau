#pragma once

#include "pg/model/Node.hpp"

namespace pg {

class Storage : public Node {
public:
    explicit Storage(std::string name);

    virtual Energy get_energy() const = 0;
    virtual Energy get_max_energy() const = 0;
    virtual Power get_charge_power() const = 0;
    virtual Power get_discharge_power() const = 0;

    virtual Power get_max_charge_power(Duration duration) const = 0;
    virtual Power get_max_discharge_power(Duration duration) const = 0;

    virtual void set_charge_power(Power power, Duration duration) = 0;
    virtual void set_discharge_power(Power power, Duration duration) = 0;

    NodeRole get_role() const override;
    Power get_power() const override;
};

class Battery : public Storage {
private:
    Power max_power;
    Energy max_energy;
    double efficiency = 0.9;
    Energy initial_energy;
    Energy energy;
    Power charge_power;
    Power discharge_power;

public:
    Battery(std::string name, Power max_power, Energy max_energy,
            double efficiency, Energy initial_energy);

    std::string get_type() const override;
    Energy get_energy() const override;
    Energy get_max_energy() const override;
    Power get_charge_power() const override;
    Power get_discharge_power() const override;

    Power get_max_charge_power(Duration duration) const override;
    Power get_max_discharge_power(Duration duration) const override;

    void set_charge_power(Power power, Duration duration) override;
    void set_discharge_power(Power power, Duration duration) override;

    void start_step(const StepContext& context) override;
    void end_step(Duration duration) override;
    void reset() override;
    std::string get_details() const override;
};

}
