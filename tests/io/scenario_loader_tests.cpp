#include "pg/io/ScenarioLoader.hpp"

#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

void write_temp_csv(const std::string& path, const std::string& content) {
    std::ofstream out(path);
    out << content;
}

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

// Test empty CSV file
TEST(ScenarioLoaderTest, EmptyFile) {
    std::string path = "build/test_empty_scenario.csv";
    write_temp_csv(path, "heure;nuages;vent\n");
    EXPECT_THROW(pg::ScenarioLoader::load_from_file(path), std::runtime_error);
    std::remove(path.c_str());
}

// Test clouds outside [0, 1]
TEST(ScenarioLoaderTest, InvalidClouds) {
    std::string path = "build/test_bad_clouds.csv";
    write_temp_csv(path, "heure;nuages;vent\n0;1.5;3.0\n");
    EXPECT_THROW(pg::ScenarioLoader::load_from_file(path), std::runtime_error);
    std::remove(path.c_str());
}

// Test negative wind speed
TEST(ScenarioLoaderTest, NegativeWind) {
    std::string path = "build/test_bad_wind.csv";
    write_temp_csv(path, "heure;nuages;vent\n0;0.5;-2.0\n");
    EXPECT_THROW(pg::ScenarioLoader::load_from_file(path), std::runtime_error);
    std::remove(path.c_str());
}

// Test non-consecutive hours
TEST(ScenarioLoaderTest, InvalidHourOrder) {
    std::string path = "build/test_bad_hours.csv";
    write_temp_csv(path, "heure;nuages;vent\n0;0.5;2.0\n2;0.5;2.0\n");
    EXPECT_THROW(pg::ScenarioLoader::load_from_file(path), std::runtime_error);
    std::remove(path.c_str());
}

// Test invalid CSV format or non-numeric values
TEST(ScenarioLoaderTest, InvalidFormat) {
    std::string path = "build/test_bad_format.csv";
    write_temp_csv(path, "heure;nuages;vent\n0;0.5abc;2.0\n");
    EXPECT_THROW(pg::ScenarioLoader::load_from_file(path), std::runtime_error);

    write_temp_csv(path, "heure;nuages;vent\n0;0.5;2.0;99\n");
    EXPECT_THROW(pg::ScenarioLoader::load_from_file(path), std::runtime_error);
    std::remove(path.c_str());
}
