#pragma once

#include "pg/model/Node.hpp"

namespace pg {

/** @brief Something that uses power (house, factory or hospital). */
class Consumer : public Node {
protected:
    Power base_demand; ///< Usual demand in MW.
    int priority = 1;  ///< 1 is the most important and is cut last.
    Power demand;      ///< Demand for the current step.
    Power shed_power;  ///< Power cut during the current step.

    /**
     * @brief Computes the demand for this step.
     *
     * @param context Time and weather of the step.
     * @return Demand in MW.
     */
    virtual Power compute_demand(const StepContext& context) const = 0;

public:
    /**
     * @brief Makes a consumer.
     *
     * @param name Name in the file, like H1 or F1.
     * @param base_demand Usual demand (base in the file).
     * @param priority Priority number (1 = highest).
     * @throws std::invalid_argument If name is empty, base_demand < 0 or priority < 1.
     */
    Consumer(std::string name, Power base_demand, int priority);

    /**
     * @brief Gets the usual demand.
     *
     * @return Base demand in MW.
     */
    Power get_base_demand() const;

    /**
     * @brief Gets the priority number.
     *
     * @return Priority (1 is the most important).
     */
    int get_priority() const;

    /**
     * @brief Gets the wanted demand for this step.
     *
     * @return Demand in MW.
     */
    Power get_demand() const;

    /**
     * @brief Gets the power cut at this step.
     *
     * @return Cut power in MW.
     */
    Power get_shed_power() const;

    /**
     * @brief Gets the power really given to this consumer.
     *
     * @return get_demand() - get_shed_power().
     */
    Power get_served_demand() const;

    /**
     * @brief Sets how much power is cut.
     *
     * @param power Power to cut. Kept between 0 and get_demand().
     */
    void set_shed_power(Power power);

    NodeRole get_role() const override;
    Power get_power() const override;
    void start_step(const StepContext& context) override;
    void end_step(Duration duration) override;
    void reset() override;
    std::string get_details() const override;
};

/** @brief Houses ("house"). Demand follows a daily wave with a peak at 19h. */
class ResidentialDistrict : public Consumer {
protected:
    Power compute_demand(const StepContext& context) const override;

public:
    /** @copydoc Consumer::Consumer */
    ResidentialDistrict(std::string name, Power base_demand, int priority);

    std::string get_type() const override;
};

/** @brief A factory ("factory"). Full demand on weekdays 6h-22h, 30% otherwise. */
class Factory : public Consumer {
protected:
    Power compute_demand(const StepContext& context) const override;

public:
    /** @copydoc Consumer::Consumer */
    Factory(std::string name, Power base_demand, int priority);

    std::string get_type() const override;
};

/** @brief A hospital ("hospital"). Always needs its full base demand. */
class Hospital : public Consumer {
protected:
    Power compute_demand(const StepContext& context) const override;

public:
    /** @copydoc Consumer::Consumer */
    Hospital(std::string name, Power base_demand, int priority);

    std::string get_type() const override;
};

}
