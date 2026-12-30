#include "pg/core/Quantity.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

// Basic tests operators
TEST(QuantityTest, Operations) {
    pg::Power p1(10.0);
    pg::Power p2(5.0);

    // Addition
    EXPECT_EQ((p1 + p2).get_value(), 15.0);
    p1 += p2;
    EXPECT_EQ(p1.get_value(), 15.0);
    
    // Substraction
    EXPECT_EQ((p1 - p2).get_value(), 10.0);
    EXPECT_EQ((-p1).get_value(), -15.0);
    p1 -= pg::Power(5.0);
    EXPECT_EQ(p1.get_value(), 10.0);
    
    // Multiplication
    EXPECT_EQ((p1 * 2.0).get_value(), 20.0);
    EXPECT_EQ((2.0 * p1).get_value(), 20.0);
    p1 *= 2.0;
    EXPECT_EQ(p1.get_value(), 20.0);
    
    // Division
    EXPECT_EQ((p1 / 2.0).get_value(), 10.0);
    EXPECT_EQ(p1 / p2, 4.0);
    p1 /= 4.0;
    EXPECT_EQ(p1.get_value(), 5.0);
}

// Comparison tests between two quantities
TEST(QuantityTest, Comparisons) {
    pg::Power low(10.0);
    pg::Power high(20.0);

    EXPECT_TRUE(low == pg::Power(10.0));
    EXPECT_TRUE(low != high);
    EXPECT_TRUE(low < high);
    EXPECT_TRUE(low <= pg::Power(10.0));
    EXPECT_TRUE(high > low);
    EXPECT_TRUE(high >= low);
}

// Printing tests with the unit
TEST(QuantityTest, Print) {
    std::ostringstream out;
    out << pg::Power(50.0) << " / " << pg::Energy(100.0);
    EXPECT_EQ(out.str(), "50 MW / 100 MWh");
}

// Conversion tests between power, duration and energy
TEST(QuantityTest, Conversions) {
    pg::Power p(50.0);
    pg::Duration dt(2.0);
    pg::Energy e = p * dt;

    EXPECT_EQ(e.get_value(), 100.0);
    EXPECT_EQ((dt * p).get_value(), 100.0);
    EXPECT_EQ((e / dt).get_value(), 50.0);
}

// Check if dividing by zero throws an error
TEST(QuantityTest, ZeroDivision) {
    pg::Power p(40.0);
    pg::Energy e(60.0);

    EXPECT_THROW(p / 0.0, std::invalid_argument);
    EXPECT_THROW(p / pg::Power(0.0), std::invalid_argument);
    EXPECT_THROW(e / pg::Duration(0.0), std::invalid_argument);
}