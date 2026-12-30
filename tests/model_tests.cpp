#include "pg/model/Consumer.hpp"
#include "pg/model/Junction.hpp"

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
    pg::StepContext ctx;
    ctx.hour = 12;

    j0.start_step(ctx);
    j0.end_step(pg::Duration(1.0));
    j0.reset();

    EXPECT_EQ(j0.get_power().get_value(), 0.0);
}

// Test that an empty node name throws an error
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
