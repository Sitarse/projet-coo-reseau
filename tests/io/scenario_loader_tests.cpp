#include "pg/io/ScenarioLoader.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

// Test adding and reading a step
TEST(ScenarioTest, AddStep) {
    
    pg::Scenario scenario;
    EXPECT_TRUE(scenario.is_empty());

    pg::StepContext step1;
    step1.step = 0;
    step1.hour = 19;
    step1.day = 0;
    step1.clouds = 0.15;
    step1.wind_speed = 4.2;
    scenario.add_step(step1);

    EXPECT_FALSE(scenario.is_empty());

    EXPECT_EQ(scenario.get_size(), 1);
    EXPECT_EQ(scenario.at(0).hour, 19);

    EXPECT_EQ(scenario.at(0).clouds, 0.15);
    EXPECT_EQ(scenario.at(0).wind_speed, 4.2);
}

// Test reading an invalid index
TEST(ScenarioTest, OutOfRange) {
    pg::Scenario scenario;
    EXPECT_THROW(scenario.at(-1), std::out_of_range);
    EXPECT_THROW(scenario.at(0), std::out_of_range);
}

// Test loading the default scenario file
TEST(ScenarioLoaderTest, LoadDefaultFile) {
    pg::Scenario scenario = pg::ScenarioLoader::load_from_file("data/scenario.csv");

    EXPECT_EQ(scenario.get_size(), 168);

    EXPECT_EQ(scenario.at(0).hour, 0);
    EXPECT_EQ(scenario.at(0).day, 0);
    EXPECT_EQ(scenario.at(0).clouds, 0.39);
    EXPECT_EQ(scenario.at(0).wind_speed, 1.8);

    EXPECT_EQ(scenario.at(25).hour, 1);
    EXPECT_EQ(scenario.at(25).day, 1);

    EXPECT_EQ(scenario.at(167).hour, 23);
    EXPECT_EQ(scenario.at(167).day, 6);
    EXPECT_EQ(scenario.at(167).clouds, 0.20);
    EXPECT_EQ(scenario.at(167).wind_speed, 4.9);
}

// Test loading a missing file
TEST(ScenarioLoaderTest, MissingFile) {
    
    EXPECT_THROW(pg::ScenarioLoader::load_from_file("data/unknown.csv"), std::runtime_error);
}
