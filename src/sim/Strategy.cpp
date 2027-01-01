#include "pg/sim/Strategy.hpp"

namespace pg {

    // Total demand of all consumers
    Power get_total_demand(const Grid& grid) {
        Power total(0.0);
        for (Consumer* c : grid.get_consumers()) {
            total += c->get_demand();
        }
        return total;
    }

    // Total available renewable power
    Power get_total_renewable(const Grid& grid) {
        Power total(0.0);
        for (RenewableProducer* r : grid.get_renewables()) {
            total += r->get_available();
        }
        return total;
    }

    // Charge batteries using excess power, returns remaining excess
    Power charge_batteries(Grid& grid, Power excess, Duration dt) {
        for (Storage* b : grid.get_storages()) {
            if (excess > Power(0.0)) {
                b->set_charge_power(excess, dt);
                excess -= b->get_charge_power();
            }
        }
        return excess;
    }

    // Discharge batteries (keeps reserve unless emergency is true)
    Power discharge_batteries(Grid& grid, Power needed, Duration dt, double reserve, bool emergency) {
        
        for (Storage* b : grid.get_storages()) {
            if (needed > Power(0.0)) {
                Power limit = b->get_max_discharge_power(dt);

                if (!emergency) {
                    Energy min_energy = b->get_max_energy() * reserve;
                    if (b->get_energy() <= min_energy) {
                        limit = Power(0.0);
                    } else {
                        Power safe = ((b->get_energy() - min_energy) * 0.9) / dt;
                        if (safe < limit) {
                            limit = safe;
                        }
                    }
                }

                Power before = b->get_discharge_power();
                Power give = limit - before;
                if (give > needed) {
                    give = needed;
                }
                if (give > Power(0.0)) {
                    b->set_discharge_power(before + give, dt);
                    needed -= (b->get_discharge_power() - before);
                }
            }
        }
        return needed;
    }

    // Increase thermal plants in the sorted order
    Power increase_thermals(DynamicArray<DispatchableProducer*>& plants, Power needed, Duration dt) {
        for (DispatchableProducer* p : plants) {
            if (needed > Power(0.0)) {
                Power before = p->get_power();
                p->set_power(before + needed, dt);
                needed -= (p->get_power() - before);
            }
        }
        return needed;
    }

    // Decrease thermal plants in the sorted order
    Power decrease_thermals(DynamicArray<DispatchableProducer*>& plants, Power excess, Duration dt) {
        for (DispatchableProducer* p : plants) {
            if (excess > Power(0.0)) {
                Power before = p->get_power();
                p->set_power(before - excess, dt);
                excess -= (before - p->get_power());
            }
        }
        return excess;
    }

    // Sort plants by cost or by CO2
    void sort_plants(DynamicArray<DispatchableProducer*>& plants, bool by_co2) {
        int size = plants.get_size();
        for (int i = 0; i < size; i++) {
            for (int j = i + 1; j < size; j++) {
                bool better = false;
                if (by_co2) {
                    better = plants[j]->get_co2_rate() < plants[i]->get_co2_rate();
                } else {
                    better = plants[j]->get_cost_rate() < plants[i]->get_cost_rate();
                }

                if (better) {
                    DispatchableProducer* temp = plants[i];
                    plants[i] = plants[j];
                    plants[j] = temp;
                }
            }
        }
    }

    // Run S1 (cheapest first) or S2 (cleanest first)
    void run_dispatch(Grid& grid, Duration dt, double reserve, bool by_co2) {
        DynamicArray<DispatchableProducer*> plants = grid.get_controllables();
        sort_plants(plants, by_co2);

        // Put all thermal plants at their minimum power
        Power min_thermal(0.0);
        for (DispatchableProducer* p : plants) {
            p->set_power(p->get_min_power(dt), dt);
            min_thermal += p->get_power();
        }

        Power missing = get_total_demand(grid) - get_total_renewable(grid) - min_thermal;
        if (missing < Power(0.0)) {
            charge_batteries(grid, -missing, dt);
            return;
        }

        missing = discharge_batteries(grid, missing, dt, reserve, false);
        missing = increase_thermals(plants, missing, dt);
        if (missing > Power(0.0)) {
            discharge_batteries(grid, missing, dt, reserve, true);
        }
    }

    // S1: Economic

    EconomicStrategy::EconomicStrategy(double reserve) {
        this->reserve = reserve;
    }

    std::string EconomicStrategy::get_name() const {
        return "Economic";
    }

    void EconomicStrategy::dispatch(Grid& grid, const StepContext& step) const {
        run_dispatch(grid, step.duration, reserve, false);
    }

    // S2: Low carbon

    LowCarbonStrategy::LowCarbonStrategy(double reserve) {
        this->reserve = reserve;
    }

    std::string LowCarbonStrategy::get_name() const {
        return "Low carbon";
    }

    void LowCarbonStrategy::dispatch(Grid& grid, const StepContext& step) const {
        run_dispatch(grid, step.duration, reserve, true);
    }

    // S3: Smoothing

    SmoothStrategy::SmoothStrategy(double reserve) {
        this->reserve = reserve;
    }

    std::string SmoothStrategy::get_name() const {
        return "Smoothing";
    }

    void SmoothStrategy::dispatch(Grid& grid, const StepContext& step) const {
        
        Duration dt = step.duration;
        DynamicArray<DispatchableProducer*> plants = grid.get_controllables();
        sort_plants(plants, false);

        // Start thermal plants from their last power
        Power thermal(0.0);
        for (DispatchableProducer* p : plants) {
            p->set_power(p->get_previous_power(), dt);
            thermal += p->get_power();
        }

        Power missing = get_total_demand(grid) - get_total_renewable(grid) - thermal;
        if (missing < Power(0.0)) {
            Power excess = charge_batteries(grid, -missing, dt);
            decrease_thermals(plants, excess, dt);
        }
        
        else if (missing > Power(0.0)) {
            missing = discharge_batteries(grid, missing, dt, reserve, false);
            missing = increase_thermals(plants, missing, dt);
            if (missing > Power(0.0)) {
                discharge_batteries(grid, missing, dt, reserve, true);
            }
        }
    }
}
