#include "pg/core/ParamMap.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

// Test reading parameters
TEST(ParamMapTest, ReadValues) {
    pg::ParamMap params;
    EXPECT_TRUE(params.is_empty());

    params.set("pmax", "60");
    params.set("co2", "0.4");
    params.set("priorite", "2");

    EXPECT_EQ(params.get_size(), 3u);
    EXPECT_TRUE(params.has("pmax"));
    EXPECT_EQ(params.get_text("pmax"), "60");
    EXPECT_EQ(params.get_number("pmax"), 60.0);
    EXPECT_EQ(params.get_number("co2"), 0.4);
    EXPECT_EQ(params.get_int("priorite"), 2);
}

// Test invalid parameters
TEST(ParamMapTest, Errors) {
    pg::ParamMap params;
    params.set("pmax", "60");
    params.set("bad", "42abc");

    EXPECT_THROW(params.get_number("missing"), std::runtime_error);
    EXPECT_THROW(params.set("pmax", "70"), std::runtime_error);
    EXPECT_THROW(params.get_number("bad"), std::runtime_error);
    EXPECT_THROW(params.get_int("bad"), std::runtime_error);
}
