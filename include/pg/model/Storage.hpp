#pragma once

#include "pg/model/Node.hpp"

namespace pg {

/** @brief Base class for things that store energy, like a battery. */
class Storage : public Node {
public:
    /**
     * @brief Makes a storage node.
     *
     * @param name Name in the file, like B1.
     * @throws std::invalid_argument If the name is empty.
     */
    explicit Storage(std::string name);

    /**
     * @brief Gets the energy stored now.
     *
     * @return Energy in MWh.
     */
    virtual Energy get_energy() const = 0;

    /**
     * @brief Gets the maximum energy it can hold.
     *
     * @return Capacity in MWh.
     */
    virtual Energy get_max_energy() const = 0;

    /**
     * @brief Gets the power taken from the grid to charge now.
     *
     * @return Charging power in MW.
     */
    virtual Power get_charge_power() const = 0;

    /**
     * @brief Gets the power given to the grid now.
     *
     * @return Discharging power in MW.
     */
    virtual Power get_discharge_power() const = 0;

    /**
     * @brief Gets the most power it can take to charge during a step.
     *
     * @param duration Time of one step.
     * @return Max charging power in MW.
     * @pre duration > 0.
     */
    virtual Power get_max_charge_power(Duration duration) const = 0;

    /**
     * @brief Gets the most power it can give back during a step.
     *
     * @param duration Time of one step.
     * @return Max discharging power in MW.
     * @pre duration > 0.
     */
    virtual Power get_max_discharge_power(Duration duration) const = 0;

    /**
     * @brief Sets the charging power. Discharge is set to 0.
     *
     * @param power Wanted charging power. Kept within valid limits.
     * @param duration Time of one step.
     */
    virtual void set_charge_power(Power power, Duration duration) = 0;

    /**
     * @brief Sets the discharging power. Charge is set to 0.
     *
     * @param power Wanted discharging power. Kept within valid limits.
     * @param duration Time of one step.
     */
    virtual void set_discharge_power(Power power, Duration duration) = 0;

    NodeRole get_role() const override;
    Power get_power() const override;
};

/** @brief A battery ("battery"). Cannot charge and discharge at the same time. */
class Battery : public Storage {
private:
    Power max_power;        ///< Max power for charge or discharge in MW.
    Energy max_energy;      ///< Max stored energy in MWh.
    double efficiency = 0.9; ///< Efficiency (0 < efficiency <= 1).
    Energy initial_energy;  ///< Energy stored at step 0.
    Energy energy;          ///< Current stored energy in MWh.
    Power charge_power;     ///< Current charging power in MW.
    Power discharge_power;  ///< Current discharging power in MW.

public:
    /**
     * @brief Makes a battery.
     *
     * @param name Name in the file.
     * @param max_power Max power in or out (pmax in the file).
     * @param max_energy Max energy it can hold (capacite in the file).
     * @param efficiency Efficiency, like 0.9 (rendement in the file).
     * @param initial_energy Energy at the start (soc in the file).
     * @throws std::invalid_argument If a value is out of bounds.
     */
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
