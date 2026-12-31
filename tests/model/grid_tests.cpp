#include "pg/model/Consumer.hpp"
#include "pg/model/Grid.hpp"
#include "pg/model/Junction.hpp"
#include "pg/model/Line.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/model/Storage.hpp"
#include "pg/model/ThermalPlants.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

// Test line flow magnitude, load ratio, and overload flag
TEST(LineTest, FlowLoadRatioAndOverload) {
    pg::Junction j0("J0");
    pg::Junction j1("J1");
    pg::Line line("L2", &j0, &j1, pg::Power(50.0));

    EXPECT_EQ(line.get_name(), "L2");
    EXPECT_EQ(line.get_flow().get_value(), 0.0);
    EXPECT_FALSE(line.is_overloaded());

    // Negative power must become a positive flow
    line.set_flow(pg::Power(-40.0));
    EXPECT_NEAR(line.get_flow().get_value(), 40.0, 1e-6);
    EXPECT_NEAR(line.get_load_ratio(), 0.8, 1e-6);
    EXPECT_FALSE(line.is_overloaded());

    // Above capacity -> overloaded
    line.set_flow(pg::Power(57.0));
    EXPECT_NEAR(line.get_load_ratio(), 1.14, 1e-6);
    EXPECT_TRUE(line.is_overloaded());
}

// Test invalid line parameters
TEST(LineTest, InvalidArguments) {
    pg::Junction j0("J0");
    pg::Junction j1("J1");

    EXPECT_THROW(pg::Line("", &j0, &j1, pg::Power(50.0)), std::invalid_argument);
    EXPECT_THROW(pg::Line("L1", nullptr, &j1, pg::Power(50.0)), std::invalid_argument);
    EXPECT_THROW(pg::Line("L1", &j0, &j0, pg::Power(50.0)), std::invalid_argument);
    EXPECT_THROW(pg::Line("L1", &j0, &j1, pg::Power(0.0)), std::invalid_argument);
    EXPECT_THROW(pg::Line("L1", &j0, &j1, pg::Power(-10.0)), std::invalid_argument);
}

// Test mandatory check #9: line flows, load ratios, overload and reset on the default grid
TEST(GridTest, FlowsAndLoadRatios) {
    pg::Grid grid;

    auto* j0 = new pg::Junction("J0");
    auto* g1 = new pg::GasPlant("G1", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(0.0));
    auto* c1 = new pg::CoalPlant("C1", pg::Power(30.0), 5.0, 40.0, 0.95, pg::Power(0.0));
    auto* j1 = new pg::Junction("J1");
    auto* s1 = new pg::SolarPlant("S1", pg::Power(50.0));
    auto* w1 = new pg::WindTurbine("W1", pg::Power(40.0));
    auto* b1 = new pg::Battery("B1", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(100.0));
    auto* j2 = new pg::Junction("J2");
    auto* h1 = new pg::ResidentialDistrict("H1", pg::Power(40.0), 2);
    auto* f1 = new pg::Factory("F1", pg::Power(30.0), 3);
    auto* ho1 = new pg::Hospital("HO1", pg::Power(8.0), 1);

    grid.add_node(j0);
    grid.add_node(g1);
    grid.add_node(c1);
    grid.add_node(j1);
    grid.add_node(s1);
    grid.add_node(w1);
    grid.add_node(b1);
    grid.add_node(j2);
    grid.add_node(h1);
    grid.add_node(f1);
    grid.add_node(ho1);

    grid.add_line("L1", "J0", "G1", pg::Power(80.0));
    grid.add_line("L2", "J0", "J1", pg::Power(50.0));
    grid.add_line("L3", "J1", "S1", pg::Power(60.0));
    grid.add_line("L4", "J1", "W1", pg::Power(50.0));
    grid.add_line("L5", "J1", "B1", pg::Power(30.0));
    grid.add_line("L6", "J0", "J2", pg::Power(80.0));
    grid.add_line("L7", "J2", "H1", pg::Power(50.0));
    grid.add_line("L8", "J2", "F1", pg::Power(40.0));
    grid.add_line("L9", "J2", "HO1", pg::Power(10.0));
    grid.add_line("L10", "J0", "C1", pg::Power(40.0));

    EXPECT_EQ(grid.get_root(), j0);
    EXPECT_EQ(grid.get_renewables().get_size(), 2u);
    EXPECT_EQ(grid.get_controllables().get_size(), 2u);
    EXPECT_EQ(grid.get_consumers().get_size(), 3u);
    EXPECT_EQ(grid.get_storages().get_size(), 1u);

    // Saturday 19h with strong wind: W1 = 40 MW, B1 = 17 MW, H1 = -40 MW, F1 = -9 MW, HO1 = -8 MW
    pg::StepContext ctx;
    ctx.day = 5;
    ctx.hour = 19;
    ctx.clouds = 0.0;
    ctx.wind_speed = 13.5;

    for (std::size_t i = 0; i < grid.get_nodes().get_size(); ++i) {
        grid.get_nodes()[i]->start_step(ctx);
    }
    b1->set_discharge_power(pg::Power(17.0), pg::Duration(1.0));

    grid.check_tree();
    grid.update_line_flows();

    // L2 carries W1 (40) + B1 (17) = 57 MW over 50 MW capacity -> overloaded (1.14)
    EXPECT_NEAR(grid.get_lines()[1].get_flow().get_value(), 57.0, 1e-6);
    EXPECT_NEAR(grid.get_lines()[1].get_load_ratio(), 1.14, 1e-6);
    EXPECT_TRUE(grid.get_lines()[1].is_overloaded());

    // L6 carries H1 (40) + F1 (9) + HO1 (8) = 57 MW over 80 MW capacity
    EXPECT_NEAR(grid.get_lines()[5].get_flow().get_value(), 57.0, 1e-6);
    EXPECT_NEAR(grid.get_lines()[5].get_load_ratio(), 57.0 / 80.0, 1e-6);
    EXPECT_FALSE(grid.get_lines()[5].is_overloaded());

    // L9 carries HO1 (8 MW) over 10 MW capacity -> 0.8
    EXPECT_NEAR(grid.get_lines()[8].get_load_ratio(), 0.8, 1e-6);
    EXPECT_EQ(grid.count_overloaded_lines(), 1u);

    // Tree structure check
    EXPECT_EQ(grid.get_children_of(j0).get_size(), 4u);
    EXPECT_EQ(grid.get_children_of(j1).get_size(), 3u);
    EXPECT_EQ(grid.get_children_of(j2).get_size(), 3u);

    // Reset clears line flows
    grid.reset();
    EXPECT_EQ(grid.get_lines()[1].get_flow().get_value(), 0.0);
    EXPECT_EQ(grid.count_overloaded_lines(), 0u);
}

// Test rejecting invalid grid topologies (cycles, disconnected, missing root, unknown nodes)
TEST(GridTest, InvalidTopologies) {
    // Empty grid
    pg::Grid empty;
    EXPECT_THROW(empty.check_tree(), std::runtime_error);

    // Missing junction
    pg::Grid no_root;
    no_root.add_node(new pg::SolarPlant("S1", pg::Power(50.0)));
    EXPECT_THROW(no_root.check_tree(), std::runtime_error);

    // Cycle (triangle)
    pg::Grid cycle;
    cycle.add_node(new pg::Junction("J0"));
    cycle.add_node(new pg::Junction("J1"));
    cycle.add_node(new pg::Junction("J2"));
    cycle.add_line("L1", "J0", "J1", pg::Power(50.0));
    cycle.add_line("L2", "J1", "J2", pg::Power(50.0));
    cycle.add_line("L3", "J2", "J0", pg::Power(50.0));
    EXPECT_THROW(cycle.check_tree(), std::runtime_error);

    // Parallel lines between two nodes (2-node cycle)
    pg::Grid parallel;
    parallel.add_node(new pg::Junction("J0"));
    parallel.add_node(new pg::SolarPlant("S1", pg::Power(50.0)));
    parallel.add_line("L1", "J0", "S1", pg::Power(50.0));
    parallel.add_line("L2", "J0", "S1", pg::Power(50.0));
    EXPECT_THROW(parallel.check_tree(), std::runtime_error);

    // Disconnected graph
    pg::Grid disconnected;
    disconnected.add_node(new pg::Junction("J0"));
    disconnected.add_node(new pg::SolarPlant("S1", pg::Power(50.0)));
    EXPECT_THROW(disconnected.check_tree(), std::runtime_error);

    // Unknown node and duplicate names
    pg::Grid errs;
    errs.add_node(new pg::Junction("J0"));
    pg::Junction dup("J0");
    EXPECT_THROW(errs.add_node(&dup), std::runtime_error);
    EXPECT_THROW(errs.add_line("L1", "J0", "UNKNOWN", pg::Power(50.0)), std::runtime_error);

    errs.add_node(new pg::SolarPlant("S1", pg::Power(50.0)));
    errs.add_line("L1", "J0", "S1", pg::Power(50.0));
    EXPECT_THROW(errs.add_line("L1", "J0", "S1", pg::Power(50.0)), std::runtime_error);
}
