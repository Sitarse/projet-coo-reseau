#include "pg/core/DynamicArray.hpp"

#include <gtest/gtest.h>
#include <algorithm>
#include <stdexcept>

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
