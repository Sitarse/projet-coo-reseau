#include "pg/model/Junction.hpp"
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