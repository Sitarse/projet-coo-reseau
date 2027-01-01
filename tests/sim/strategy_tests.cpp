#include "pg/model/Consumer.hpp"
#include "pg/model/Grid.hpp"
#include "pg/model/Storage.hpp"
#include "pg/model/ThermalPlants.hpp"
#include "pg/sim/Strategy.hpp"

#include <gtest/gtest.h>

// S1: coal is cheaper than gas so it runs first
TEST(StrategyTest, EconomicOrder) {
    pg::Grid grid1;
    pg::GasPlant* gas = new pg::GasPlant("Gas", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(0.0));
    pg::CoalPlant* coal = new pg::CoalPlant("Coal", pg::Power(30.0), 8.0, 40.0, 0.95, pg::Power(0.0));
    pg::Hospital* hosp = new pg::Hospital("Hosp", pg::Power(15.0), 1);

    grid1.add_node(gas);
    grid1.add_node(coal);
    grid1.add_node(hosp);

    pg::StepContext step;
    for (pg::Node* n : grid1.get_nodes()) {
        n->start_step(step);
    }
    pg::EconomicStrategy s1;
    s1.dispatch(grid1, step);

    EXPECT_EQ(coal->get_power().get_value(), 8.0);
    EXPECT_EQ(gas->get_power().get_value(), 7.0);
}

// S2: gas has less CO2 than coal
TEST(StrategyTest, LowCarbonOrder) {
    pg::Grid grid2;
    pg::GasPlant* gas = new pg::GasPlant("Gas", pg::Power(50.0), 25.0, 90.0, 0.4, pg::Power(0.0));
    pg::CoalPlant* coal = new pg::CoalPlant("Coal", pg::Power(30.0), 10.0, 40.0, 0.95, pg::Power(0.0));
    pg::Factory* fac = new pg::Factory("Fac", pg::Power(18.0), 3);

    grid2.add_node(gas);
    grid2.add_node(coal);
    grid2.add_node(fac);

    pg::StepContext step;
    step.day = 1;
    step.hour = 10;
    gas->start_step(step);
    coal->start_step(step);
    fac->start_step(step);

    pg::LowCarbonStrategy strat;
    strat.dispatch(grid2, step);
    EXPECT_EQ(gas->get_power().get_value(), 18.0);
    EXPECT_EQ(coal->get_power().get_value(), 0.0);
}

// Battery stays at 20% reserve if gas can cover the demand
TEST(StrategyTest, BatteryReserve) {
    pg::Grid grid3;
    pg::GasPlant* gas = new pg::GasPlant("Gas", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(0.0));
    pg::Battery* bat = new pg::Battery("Bat", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(20.0));
    pg::Hospital* hosp = new pg::Hospital("Hosp", pg::Power(12.0), 1);

    grid3.add_node(gas);
    grid3.add_node(bat);
    grid3.add_node(hosp);

    pg::StepContext step;
    for (pg::Node* n : grid3.get_nodes()) {
        n->start_step(step);
    }
    pg::LowCarbonStrategy s2;
    s2.dispatch(grid3, step);

    EXPECT_EQ(bat->get_discharge_power().get_value(), 0.0);
    EXPECT_EQ(gas->get_power().get_value(), 12.0);
}

// Emergency case: battery uses its reserve when thermal is maxed out
TEST(StrategyTest, EmergencyReserve) {
    pg::Grid grid4;
    pg::GasPlant* gas = new pg::GasPlant("Gas", pg::Power(60.0), 10.0, 90.0, 0.4, pg::Power(0.0));
    pg::Battery* bat = new pg::Battery("Bat", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(20.0));
    pg::Hospital* hosp = new pg::Hospital("Hosp", pg::Power(23.0), 1);

    grid4.add_node(gas);
    grid4.add_node(bat);
    grid4.add_node(hosp);

    pg::StepContext step;
    gas->start_step(step);
    bat->start_step(step);
    hosp->start_step(step);

    pg::LowCarbonStrategy s2;
    s2.dispatch(grid4, step);

    EXPECT_EQ(gas->get_power().get_value(), 10.0);
    EXPECT_EQ(bat->get_discharge_power().get_value(), 13.0);
}

// S3: battery absorbs the extra demand so gas does not change
TEST(StrategyTest, SmoothThermal) {
    pg::Grid grid5;
    pg::GasPlant* gas = new pg::GasPlant("Gas", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(15.0));
    pg::Battery* bat = new pg::Battery("Bat", pg::Power(25.0), pg::Energy(100.0), 0.9, pg::Energy(60.0));
    pg::ResidentialDistrict* house = new pg::ResidentialDistrict("House", pg::Power(24.0), 2);

    grid5.add_node(gas);
    grid5.add_node(bat);
    grid5.add_node(house);

    pg::StepContext step;
    step.hour = 19; // peak demand = 24 MW
    for (pg::Node* n : grid5.get_nodes()) {
        n->start_step(step);
    }

    pg::SmoothStrategy s3;
    s3.dispatch(grid5, step);

    EXPECT_EQ(gas->get_power().get_value(), 15.0);
    EXPECT_EQ(bat->get_discharge_power().get_value(), 9.0);
}
