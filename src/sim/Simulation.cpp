#include "pg/sim/Simulation.hpp"

#include <stdexcept>

namespace pg {

    // Grid balance (positive = excess, negative = missing)
    Power get_balance(const Grid& grid) {
        Power total(0.0);
        for (Node* n : grid.get_nodes()) {
            total += n->get_power();
        }
        return total;
    }

    // Fix deficit with batteries then shedding
    void fix_deficit(Grid& grid, Shedding* shedding, Power missing, Duration dt) {
        
        for (Storage* b : grid.get_storages()) {
            Power charge = b->get_charge_power();
            if (missing > Power(0.0) && charge > Power(0.0)) {
                Power cut = missing;
                if (cut > charge) {
                    cut = charge;
                }
                b->set_charge_power(charge - cut, dt);
                missing -= cut;
            }
        }

        if (missing > Power(0.0)) {
            shedding->apply(grid, missing);
        }
    }

    // Use excess power on batteries
    Power fix_excess(Grid& grid, Power excess, Duration dt) {
        
        for (Storage* b : grid.get_storages()) {
            Power discharge = b->get_discharge_power();
            if (excess > Power(0.0) && discharge > Power(0.0)) {
                Power cut = excess;
                if (cut > discharge) {
                    cut = discharge;
                }
                b->set_discharge_power(discharge - cut, dt);
                excess -= cut;
            }
        }

        for (Storage* b : grid.get_storages()) {
            if (excess > Power(0.0) && b->get_discharge_power() == Power(0.0)) {
                Power before = b->get_charge_power();
                b->set_charge_power(before + excess, dt);
                excess -= (b->get_charge_power() - before);
            }
        }

        for (RenewableProducer* r : grid.get_renewables()) {
            if (excess > Power(0.0) && r->get_power() > Power(0.0)) {
                Power before = r->get_power();
                Power cut = excess;
                if (cut > before) {
                    cut = before;
                }
                r->set_power(before - cut);
                excess -= cut;
            }
        }
        return excess;
    }

    // Save the numbers of this hour
    StepResult collect_result(const Grid& grid, int step_num, Power surplus, Duration dt) {
        StepResult res;
        res.step = step_num;
        res.surplus = surplus;
        res.overloads = grid.count_overloaded_lines();

        for (Consumer* c : grid.get_consumers()) {
            res.demand += c->get_demand();
            res.shed += c->get_shed_power();
        }
        for (RenewableProducer* r : grid.get_renewables()) {
            res.renewable += r->get_power();
            res.curtailed += r->get_wasted();
        }
        for (DispatchableProducer* p : grid.get_controllables()) {
            res.thermal += p->get_power();
            res.cost += p->get_cost(dt);
            res.co2 += p->get_emissions(dt);
        }
        for (Storage* b : grid.get_storages()) {
            res.charge += b->get_charge_power();
            res.discharge += b->get_discharge_power();
        }

        return res;
    }

    Simulation::Simulation(Grid* grid, const Scenario& scenario, Strategy* strategy, Shedding* shedding) {
        if (grid == nullptr || strategy == nullptr || shedding == nullptr) {
            throw std::invalid_argument("Simulation args cannot be null");
        }

        this->grid = grid;
        this->scenario = scenario;
        this->strategy = strategy;
        this->shedding = shedding;
        this->current_step = 0;
    }

    Simulation::~Simulation() {
        delete strategy;
        delete shedding;
    }

    bool Simulation::is_finished() const {
        return current_step >= scenario.get_size();
    }

    int Simulation::get_current_step() const {
        return current_step;
    }

    const Strategy* Simulation::get_strategy() const {
        return strategy;
    }

    void Simulation::set_strategy(Strategy* new_strategy) {
        if (new_strategy == nullptr) {
            throw std::invalid_argument("Strategy cannot be null");
        }
        delete strategy;
        strategy = new_strategy;
    }

    void Simulation::reset() {
        grid->reset();
        current_step = 0;
    }

    StepResult Simulation::step() {
        
        if (is_finished()) {
            throw std::out_of_range("Simulation is already finished");
        }

        StepContext step = scenario.at(current_step);
        Duration dt = step.duration;

        for (Node* n : grid->get_nodes()) {
            n->start_step(step);
        }

        strategy->dispatch(*grid, step);

        Power balance = get_balance(*grid);
        Power surplus(0.0);

        if (balance < Power(0.0)) {
            fix_deficit(*grid, shedding, -balance, dt);
        } 
        
        else if (balance > Power(0.0)) {
            surplus = fix_excess(*grid, balance, dt);
        }

        grid->update_line_flows();
        StepResult res = collect_result(*grid, current_step, surplus, dt);

        for (Node* n : grid->get_nodes()) {
            n->end_step(dt);
        }

        current_step++;
        return res;
    }

    DynamicArray<StepResult> Simulation::run_all() {
        DynamicArray<StepResult> results;
        while (!is_finished()) {
            results.add(step());
        }
        return results;
    }
}
