#include "pg/model/Storage.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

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
