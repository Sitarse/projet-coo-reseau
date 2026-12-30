#pragma once

#include "pg/model/Node.hpp"

namespace pg {

class Consumer : public Node {
protected:
    Power base_demand;
    int priority = 1;
    Power demand;
    Power shed_power;

    // Computes theoretical demand D(t) for the current step.
    virtual Power compute_demand(const StepContext& context) const = 0;

public:
    Consumer(std::string name, Power base_demand, int priority);

    Power get_base_demand() const;
    int get_priority() const;
    Power get_demand() const;
    Power get_shed_power() const;
    Power get_served_demand() const;

    // Sets shed power, clamped between 0 and the current demand.
    void set_shed_power(Power power);

    NodeRole get_role() const override;
    Power get_power() const override;
    void start_step(const StepContext& context) override;
    void end_step(Duration duration) override;
    void reset() override;
    std::string get_details() const override;
};

class ResidentialDistrict : public Consumer {
protected:
    Power compute_demand(const StepContext& context) const override;

public:
    ResidentialDistrict(std::string name, Power base_demand, int priority);
    std::string get_type() const override;
};

class Factory : public Consumer {
protected:
    Power compute_demand(const StepContext& context) const override;

public:
    Factory(std::string name, Power base_demand, int priority);
    std::string get_type() const override;
};

class Hospital : public Consumer {
protected:
    Power compute_demand(const StepContext& context) const override;

public:
    Hospital(std::string name, Power base_demand, int priority);
    std::string get_type() const override;
};

}
