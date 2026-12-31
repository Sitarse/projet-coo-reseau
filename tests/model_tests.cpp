#include "pg/model/Consumer.hpp"
#include "pg/model/Grid.hpp"
#include "pg/model/Junction.hpp"
#include "pg/model/Line.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/model/ThermalPlants.hpp"
#include "pg/model/Storage.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

// ================== JunctionTest & NodeTest ==================

// Test junction properties
TEST(JunctionTest, Info) {
    pg::Junction j0("J0");

    EXPECT_EQ(j0.get_name(), "J0");
    EXPECT_EQ(j0.get_type(), "junction");
    EXPECT_TRUE(j0.get_role() == pg::NodeRole::Junction);
    EXPECT_EQ(j0.get_power().get_value(), 0.0);
}

// Test running a step and reset
TEST(JunctionTest, StepAndReset) {
    pg::Junction j0("J0");
    pg::StepContext step;
    step.hour = 12;

    j0.start_step(step);
    j0.end_step(pg::Duration(1.0));
    j0.reset();

    EXPECT_EQ(j0.get_power().get_value(), 0.0);
}

// Test empty name error
TEST(NodeTest, EmptyName) {
    EXPECT_THROW(pg::Junction(""), std::invalid_argument);
}

// ================== ConsumerTest ==================

// Test residential demand curve (peak at 19h, minimum at 7h, mid at 13h)
TEST(ConsumerTest, ResidentialProfile) {
    pg::ResidentialDistrict house("H1", pg::Power(40.0), 2);
    pg::StepContext ctx;

    EXPECT_EQ(house.get_type(), "house");
    EXPECT_TRUE(house.get_role() == pg::NodeRole::Consumer);
    EXPECT_EQ(house.get_priority(), 2);

    ctx.hour = 19;
    house.start_step(ctx);
    EXPECT_NEAR(house.get_demand().get_value(), 40.0, 1e-6);
    EXPECT_NEAR(house.get_power().get_value(), -40.0, 1e-6);

    ctx.hour = 7;
    house.start_step(ctx);
    EXPECT_NEAR(house.get_demand().get_value(), 16.0, 1e-6);

    ctx.hour = 13;
    house.start_step(ctx);
    EXPECT_NEAR(house.get_demand().get_value(), 28.0, 1e-6);
}

// Test factory demand on weekdays, nights, and weekends
TEST(ConsumerTest, FactoryProfile) {
    pg::Factory factory("F1", pg::Power(30.0), 3);
    pg::StepContext ctx;

    EXPECT_EQ(factory.get_type(), "factory");

    // Monday 10h -> full load
    ctx.day = 0;
    ctx.hour = 10;
    factory.start_step(ctx);
    EXPECT_NEAR(factory.get_demand().get_value(), 30.0, 1e-6);

    // Monday 22h -> night (30%)
    ctx.hour = 22;
    factory.start_step(ctx);
    EXPECT_NEAR(factory.get_demand().get_value(), 9.0, 1e-6);

    // Monday 5h -> night (30%)
    ctx.hour = 5;
    factory.start_step(ctx);
    EXPECT_NEAR(factory.get_demand().get_value(), 9.0, 1e-6);

    // Saturday 12h -> weekend (30%)
    ctx.day = 5;
    ctx.hour = 12;
    factory.start_step(ctx);
    EXPECT_NEAR(factory.get_demand().get_value(), 9.0, 1e-6);
}

// Test hospital constant demand
TEST(ConsumerTest, HospitalProfile) {
    pg::Hospital hospital("HO1", pg::Power(8.0), 1);
    pg::StepContext ctx;

    EXPECT_EQ(hospital.get_type(), "hospital");
    EXPECT_EQ(hospital.get_priority(), 1);

    ctx.day = 6;
    ctx.hour = 3;
    hospital.start_step(ctx);
    EXPECT_NEAR(hospital.get_demand().get_value(), 8.0, 1e-6);
    EXPECT_NEAR(hospital.get_power().get_value(), -8.0, 1e-6);
}

// Test shedding bounds and served demand
TEST(ConsumerTest, SheddingAndReset) {
    pg::Hospital hospital("HO1", pg::Power(8.0), 1);
    pg::StepContext ctx;
    hospital.start_step(ctx);

    hospital.set_shed_power(pg::Power(3.0));
    EXPECT_NEAR(hospital.get_shed_power().get_value(), 3.0, 1e-6);
    EXPECT_NEAR(hospital.get_served_demand().get_value(), 5.0, 1e-6);
    EXPECT_NEAR(hospital.get_power().get_value(), -5.0, 1e-6);

    // Cannot shed more than theoretical demand
    hospital.set_shed_power(pg::Power(50.0));
    EXPECT_NEAR(hospital.get_shed_power().get_value(), 8.0, 1e-6);
    EXPECT_NEAR(hospital.get_served_demand().get_value(), 0.0, 1e-6);

    // Cannot shed a negative amount
    hospital.set_shed_power(pg::Power(-4.0));
    EXPECT_NEAR(hospital.get_shed_power().get_value(), 0.0, 1e-6);

    // Reset clears demand and shed power
    hospital.reset();
    EXPECT_NEAR(hospital.get_demand().get_value(), 0.0, 1e-6);
    EXPECT_NEAR(hospital.get_shed_power().get_value(), 0.0, 1e-6);
}

// Test invalid constructor arguments
TEST(ConsumerTest, InvalidArguments) {
    EXPECT_THROW(pg::Hospital("HO1", pg::Power(-5.0), 1), std::invalid_argument);
    EXPECT_THROW(pg::Factory("F1", pg::Power(30.0), 0), std::invalid_argument);
}

// ================== BatteryTest ==================

// Test charging and discharging energy evolution with efficiency 0.9
TEST(BatteryTest, ChargeAndDischarge) {
    pg::Battery b1("B1", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(50.0));
    pg::Duration dt(1.0);

    EXPECT_EQ(b1.get_type(), "battery");
    EXPECT_TRUE(b1.get_role() == pg::NodeRole::Storage);
    EXPECT_NEAR(b1.get_energy().get_value(), 50.0, 1e-6);

    // Charge at 20 MW for 1h -> E = 50 + 0.9 * 20 = 68 MWh
    b1.set_charge_power(pg::Power(20.0), dt);
    EXPECT_NEAR(b1.get_charge_power().get_value(), 20.0, 1e-6);
    EXPECT_NEAR(b1.get_power().get_value(), -20.0, 1e-6);
    b1.end_step(dt);
    EXPECT_NEAR(b1.get_energy().get_value(), 68.0, 1e-6);

    // Discharge at 18 MW for 1h -> E = 68 - 18 / 0.9 = 48 MWh
    b1.set_discharge_power(pg::Power(18.0), dt);
    EXPECT_NEAR(b1.get_discharge_power().get_value(), 18.0, 1e-6);
    EXPECT_NEAR(b1.get_power().get_value(), 18.0, 1e-6);
    b1.end_step(dt);
    EXPECT_NEAR(b1.get_energy().get_value(), 48.0, 1e-6);

    b1.reset();
    EXPECT_NEAR(b1.get_energy().get_value(), 50.0, 1e-6);
    EXPECT_NEAR(b1.get_power().get_value(), 0.0, 1e-6);
}

// Test mandatory check: battery cannot charge and discharge at the same time
TEST(BatteryTest, ExclusiveChargeAndDischarge) {
    pg::Battery b1("B1", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(50.0));
    pg::Duration dt(1.0);

    b1.set_charge_power(pg::Power(15.0), dt);
    EXPECT_DOUBLE_EQ(b1.get_charge_power().get_value() * b1.get_discharge_power().get_value(), 0.0);

    // Switching to discharge must reset charge power to 0
    b1.set_discharge_power(pg::Power(10.0), dt);
    EXPECT_NEAR(b1.get_charge_power().get_value(), 0.0, 1e-6);
    EXPECT_NEAR(b1.get_discharge_power().get_value(), 10.0, 1e-6);
    EXPECT_DOUBLE_EQ(b1.get_charge_power().get_value() * b1.get_discharge_power().get_value(), 0.0);

    // Switching back to charge must reset discharge power to 0
    b1.set_charge_power(pg::Power(5.0), dt);
    EXPECT_NEAR(b1.get_discharge_power().get_value(), 0.0, 1e-6);
    EXPECT_NEAR(b1.get_charge_power().get_value(), 5.0, 1e-6);
}

// Test mandatory checks: max power limits and energy bounds [0, E_max]
TEST(BatteryTest, PowerAndEnergyBounds) {
    pg::Battery b1("B1", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(91.0));
    pg::Duration dt(1.0);

    // Only 9 MWh free -> max charge is 9 / 0.9 = 10 MW (below Pmax = 25 MW)
    EXPECT_NEAR(b1.get_max_charge_power(dt).get_value(), 10.0, 1e-6);
    b1.set_charge_power(pg::Power(50.0), dt);
    EXPECT_NEAR(b1.get_charge_power().get_value(), 10.0, 1e-6);
    b1.end_step(dt);
    EXPECT_NEAR(b1.get_energy().get_value(), 100.0, 1e-6);

    // Already full -> cannot charge more
    b1.set_charge_power(pg::Power(20.0), dt);
    EXPECT_NEAR(b1.get_charge_power().get_value(), 0.0, 1e-6);

    // Near empty battery: 10 MWh stored -> max discharge is 0.9 * 10 = 9 MW
    pg::Battery low("B2", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(10.0));
    EXPECT_NEAR(low.get_max_discharge_power(dt).get_value(), 9.0, 1e-6);
    low.set_discharge_power(pg::Power(40.0), dt);
    EXPECT_NEAR(low.get_discharge_power().get_value(), 9.0, 1e-6);
    low.end_step(dt);
    EXPECT_NEAR(low.get_energy().get_value(), 0.0, 1e-6);

    // Power limit Pmax applies when enough energy is available
    pg::Battery mid("B3", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(50.0));
    mid.set_charge_power(pg::Power(100.0), dt);
    EXPECT_NEAR(mid.get_charge_power().get_value(), 25.0, 1e-6);
    mid.set_discharge_power(pg::Power(100.0), dt);
    EXPECT_NEAR(mid.get_discharge_power().get_value(), 25.0, 1e-6);
}

// Test invalid battery parameters
TEST(BatteryTest, InvalidArguments) {
    EXPECT_THROW(pg::Battery("B", pg::Power(-1.0), pg::Energy(100.0), 0.9, pg::Energy(50.0)), std::invalid_argument);
    EXPECT_THROW(pg::Battery("B", pg::Power(25.0), pg::Energy(0.0), 0.9, pg::Energy(0.0)), std::invalid_argument);
    EXPECT_THROW(pg::Battery("B", pg::Power(25.0), pg::Energy(100.0), 0.0, pg::Energy(50.0)), std::invalid_argument);
    EXPECT_THROW(pg::Battery("B", pg::Power(25.0), pg::Energy(100.0), 1.2, pg::Energy(50.0)), std::invalid_argument);
    EXPECT_THROW(pg::Battery("B", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(150.0)), std::invalid_argument);
}


// ================== RenewableTest ==================

// Test solar plant at night
TEST(SolarPlantTest, Night) {
    pg::SolarPlant solar("S1", pg::Power(50.0));
    pg::StepContext step;

    step.hour = 0;
    solar.start_step(step);
    EXPECT_EQ(solar.get_power().get_value(), 0.0);

    step.hour = 22;
    solar.start_step(step);
    EXPECT_EQ(solar.get_power().get_value(), 0.0);
}

// Test solar plant at noon with clouds
TEST(SolarPlantTest, Noon) {
    pg::SolarPlant solar("S1", pg::Power(50.0));
    pg::StepContext step;
    step.hour = 12;

    step.clouds = 0.0;
    solar.start_step(step);
    EXPECT_EQ(solar.get_power().get_value(), 50.0);

    step.clouds = 0.5;
    solar.start_step(step);
    EXPECT_EQ(solar.get_power().get_value(), 25.0);
}

// Test wind turbine at different wind speeds
TEST(WindTurbineTest, WindSpeed) {
    pg::WindTurbine wind("W1", pg::Power(40.0));
    pg::StepContext step;

    step.wind_speed = 2.0;
    wind.start_step(step);
    EXPECT_EQ(wind.get_power().get_value(), 0.0);

    step.wind_speed = 7.5;
    wind.start_step(step);
    EXPECT_EQ(wind.get_power().get_value(), 5.0);

    step.wind_speed = 15.0;
    wind.start_step(step);
    EXPECT_EQ(wind.get_power().get_value(), 40.0);

    step.wind_speed = 30.0;
    wind.start_step(step);
    EXPECT_EQ(wind.get_power().get_value(), 0.0);
}

// Test limiting renewable output power
TEST(RenewableTest, Curtailment) {
    pg::SolarPlant solar("S1", pg::Power(50.0));
    pg::StepContext step;
    step.hour = 12;
    step.clouds = 0.0;
    solar.start_step(step);

    solar.set_power(pg::Power(20.0));
    EXPECT_EQ(solar.get_power().get_value(), 20.0);
    EXPECT_EQ(solar.get_wasted().get_value(), 30.0);

    solar.set_power(pg::Power(80.0));
    EXPECT_EQ(solar.get_power().get_value(), 50.0);

    solar.set_power(pg::Power(-10.0));
    EXPECT_EQ(solar.get_power().get_value(), 0.0);
}

// ================== ThermalTest ==================

// Test ramp up limit from step 0
TEST(ThermalTest, RampUp) {
    pg::GasPlant gas("G1", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(0.0));
    pg::Duration dt(1.0);

    gas.set_power(pg::Power(50.0), dt);
    EXPECT_EQ(gas.get_power().get_value(), 20.0);
    gas.end_step(dt);

    gas.set_power(pg::Power(50.0), dt);
    EXPECT_EQ(gas.get_power().get_value(), 40.0);
    gas.end_step(dt);

    gas.set_power(pg::Power(100.0), dt);
    EXPECT_EQ(gas.get_power().get_value(), 60.0);
}

// Test ramp down limit
TEST(ThermalTest, RampDown) {
    pg::GasPlant gas("G1", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(40.0));
    pg::Duration dt(1.0);

    gas.set_power(pg::Power(10.0), dt);
    EXPECT_EQ(gas.get_power().get_value(), 20.0);
}

// Test cost calculation
TEST(ThermalTest, Cost) {
    pg::GasPlant gas("G1", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(0.0));
    pg::Duration dt(1.0);

    gas.set_power(pg::Power(20.0), dt);
    EXPECT_EQ(gas.get_cost(dt).get_value(), 1800.0);
}

// Test CO2 emissions calculation
TEST(ThermalTest, Emissions) {
    pg::CoalPlant coal("C1", pg::Power(30.0), 5.0, 40.0, 0.95, pg::Power(10.0));
    pg::Duration dt(1.0);

    coal.set_power(pg::Power(10.0), dt);
    EXPECT_EQ(coal.get_emissions(dt).get_value(), 9.5);
}

// Test resetting a thermal plant
TEST(ThermalTest, Reset) {
    pg::GasPlant gas("G1", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(10.0));
    pg::Duration dt(1.0);

    gas.set_power(pg::Power(30.0), dt);
    gas.end_step(dt);
    gas.reset();

    EXPECT_EQ(gas.get_power().get_value(), 0.0);
    EXPECT_EQ(gas.get_previous_power().get_value(), 10.0);
}

// ================== LineTest & GridTest ==================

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