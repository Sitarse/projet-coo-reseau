#include "pg/model/Junction.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/model/ThermalPlants.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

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