#include "pg/io/GridLoader.hpp"
#include "pg/io/ScenarioLoader.hpp"
#include "pg/model/Junction.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/sim/Simulation.hpp"

#include <cmath>
#include <gtest/gtest.h>

// Check power balance on all 168 hours for S1, S2 and S3
TEST(SimulationTest, Balance168Hours) {

    pg::Scenario sc = pg::ScenarioLoader::load_from_file("data/scenario.csv");

    for (int mode = 1; mode <= 3; mode++) {
        pg::Grid grid1 = pg::GridLoader::load_from_file("data/reseau.txt");
        pg::Strategy* strat = nullptr;

        if (mode == 1) {
            strat = new pg::EconomicStrategy();
        }

        else if (mode == 2) {
            strat = new pg::LowCarbonStrategy();
        }

        else {
            strat = new pg::SmoothStrategy();
        }

        pg::Simulation sim(&grid1, sc, strat, new pg::PriorityShedding());
        pg::DynamicArray<pg::StepResult> res = sim.run_all();

        EXPECT_EQ(res.get_size(), 168u);
        EXPECT_TRUE(sim.is_finished());

        for (int i = 0; i < 168; i++) {
            double prod = res[i].renewable.get_value() + res[i].thermal.get_value() + res[i].discharge.get_value();
            double cons = (res[i].demand.get_value() - res[i].shed.get_value()) + res[i].charge.get_value() + res[i].surplus.get_value();
            EXPECT_TRUE(std::abs(prod - cons) < 1e-6);
        }
    }
}

// Too much solar: curtail it before counting surplus
TEST(SimulationTest, Curtailment) {
    pg::Grid grid2;
    grid2.add_node(new pg::Junction("J0"));
    grid2.add_node(new pg::SolarPlant("Sol", pg::Power(45.0)));
    grid2.add_node(new pg::Hospital("Hosp", pg::Power(12.0), 1));
    grid2.add_line("L1", "J0", "Sol", pg::Power(60.0));
    grid2.add_line("L2", "J0", "Hosp", pg::Power(20.0));
    grid2.check_tree();

    pg::Scenario sc;
    pg::StepContext step;
    step.hour = 12;
    step.clouds = 0.0;
    sc.add_step(step);

    pg::Simulation sim(&grid2, sc, new pg::EconomicStrategy(), new pg::PriorityShedding());
    pg::StepResult r = sim.step();

    EXPECT_EQ(r.renewable.get_value(), 12.0);
    EXPECT_EQ(r.curtailed.get_value(), 33.0);
    EXPECT_EQ(r.surplus.get_value(), 0.0);
}

// Running twice after reset gives the same results
TEST(SimulationTest, Reset) {

    pg::Grid grid3 = pg::GridLoader::load_from_file("data/reseau.txt");
    pg::Scenario sc = pg::ScenarioLoader::load_from_file("data/scenario.csv");
    pg::Simulation sim(&grid3, sc, new pg::LowCarbonStrategy(), new pg::PriorityShedding());

    pg::DynamicArray<pg::StepResult> run1 = sim.run_all();
    sim.reset();
    pg::DynamicArray<pg::StepResult> run2 = sim.run_all();

    EXPECT_EQ(run1.get_size(), run2.get_size());
    EXPECT_EQ(run1[10].cost.get_value(), run2[10].cost.get_value());
    EXPECT_EQ(run1[167].co2.get_value(), run2[167].co2.get_value());
}

// Change strategy while running
TEST(SimulationTest, SwitchStrategy) {
    pg::Grid grid4 = pg::GridLoader::load_from_file("data/reseau.txt");
    pg::Scenario sc = pg::ScenarioLoader::load_from_file("data/scenario.csv");
    pg::Simulation sim(&grid4, sc, new pg::EconomicStrategy(), new pg::PriorityShedding());

    EXPECT_EQ(sim.get_strategy()->get_name(), "Economic");
    sim.step();

    sim.set_strategy(new pg::SmoothStrategy());
    EXPECT_EQ(sim.get_strategy()->get_name(), "Smoothing");
    sim.step();

    EXPECT_EQ(sim.get_current_step(), 2);
}
