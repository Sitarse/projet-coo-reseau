#include "pg/core/Quantity.hpp"
#include "pg/core/DynamicArray.hpp"
#include "pg/core/ParamMap.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <algorithm>

// ================== QuantityTest ==================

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

// ================== DynamicArrayTest ==================

// Test adding elements
TEST(DynamicArrayTest, Add) {
    pg::DynamicArray<int> arr;
    EXPECT_TRUE(arr.is_empty());

    for (int i = 0; i < 10; i++) {
        arr.add(i * 10);
    }

    EXPECT_EQ(arr.get_size(), 10u);
    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[9], 90);
}

// Test removing elements and clearing
TEST(DynamicArrayTest, Remove) {
    pg::DynamicArray<int> arr;
    arr.add(10);
    arr.add(20);

    arr.remove_last();
    EXPECT_EQ(arr.get_size(), 1u);

    arr.clear();
    EXPECT_TRUE(arr.is_empty());
    EXPECT_THROW(arr.remove_last(), std::out_of_range);
}

// Test at() with valid and invalid index
TEST(DynamicArrayTest, Access) {
    pg::DynamicArray<int> arr;
    arr.add(10);
    arr.add(20);

    EXPECT_EQ(arr.at(0), 10);
    EXPECT_EQ(arr.at(1), 20);
    EXPECT_THROW(arr.at(2), std::out_of_range);
}

// Test copying an array
TEST(DynamicArrayTest, Copy) {
    pg::DynamicArray<int> arr1;
    arr1.add(10);
    arr1.add(20);

    pg::DynamicArray<int> arr2(arr1);
    arr2[0] = 99;
    EXPECT_EQ(arr1[0], 10);
    EXPECT_EQ(arr2[0], 99);

    pg::DynamicArray<int> arr3;
    arr3 = arr2;
    EXPECT_EQ(arr3[0], 99);
}

// Test storing pointers
TEST(DynamicArrayTest, Pointers) {
    pg::DynamicArray<int*> ptrs;
    for (int i = 0; i < 5; i++) {
        ptrs.add(new int(i));
    }

    EXPECT_EQ(ptrs.get_size(), 5u);
    EXPECT_EQ(*ptrs[4], 4);

    for (std::size_t i = 0; i < ptrs.get_size(); i++) {
        delete ptrs[i];
    }
}

// Test sorting with std::sort
TEST(DynamicArrayTest, Sort) {
    pg::DynamicArray<int> arr;
    arr.add(30);
    arr.add(10);
    arr.add(20);

    std::sort(arr.begin(), arr.end());

    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);
}

// ================== ParamMapTest ==================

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