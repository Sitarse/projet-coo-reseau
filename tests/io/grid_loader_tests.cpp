#include "pg/io/GridLoader.hpp"

#include "pg/model/Junction.hpp"

#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

static void write_temp_grid(const std::string& path, const std::string& content) {
    std::ofstream out(path);
    out << content;
}

static pg::Node* create_test_custom_node(const std::string& name, const pg::ParamMap&) {
    return new pg::Junction(name);
}

// Test mandatory check #8: loading the default valid grid file
TEST(GridLoaderTest, LoadDefaultFile) {
    pg::Grid grid = pg::GridLoader::load_from_file("data/reseau.txt");

    EXPECT_EQ(grid.get_nodes().get_size(), 11u);
    EXPECT_EQ(grid.get_lines().get_size(), 10u);
    ASSERT_NE(grid.get_root(), nullptr);
    EXPECT_EQ(grid.get_root()->get_name(), "J0");

    EXPECT_EQ(grid.get_renewables().get_size(), 2u);
    EXPECT_EQ(grid.get_controllables().get_size(), 2u);
    EXPECT_EQ(grid.get_consumers().get_size(), 3u);
    EXPECT_EQ(grid.get_storages().get_size(), 1u);

    EXPECT_NE(grid.find_node("G1"), nullptr);
    EXPECT_NE(grid.find_node("C1"), nullptr);
    EXPECT_NE(grid.find_node("B1"), nullptr);
    EXPECT_NE(grid.find_node("HO1"), nullptr);
}

// Test missing grid file
TEST(GridLoaderTest, MissingFile) {
    EXPECT_THROW(pg::GridLoader::load_from_file("data/does_not_exist.txt"), std::runtime_error);
}

// Test mandatory check #8: invalid files (unknown node, cycle, missing parameter, bad syntax)
TEST(GridLoaderTest, RejectsInvalidFiles) {
    std::string path = "build/test_invalid_grid.txt";

    // Unknown node in line
    write_temp_grid(path,
        "junction J0\n"
        "line L1 J0 UNKNOWN 50\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    // Cycle in grid
    write_temp_grid(path,
        "junction J0\n"
        "junction J1\n"
        "junction J2\n"
        "line L1 J0 J1 50\n"
        "line L2 J1 J2 50\n"
        "line L3 J2 J0 50\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    // Disconnected grid
    write_temp_grid(path,
        "junction J0\n"
        "solar S1 pmax=50\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    // Missing required parameter
    write_temp_grid(path,
        "junction J0\n"
        "gas G1 pmax=60 rampe=20\n"
        "line L1 J0 G1 80\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    // Unknown equipment type
    write_temp_grid(path,
        "junction J0\n"
        "nuclear N1 pmax=100\n"
        "line L1 J0 N1 100\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    // Malformed parameter without '='
    write_temp_grid(path,
        "junction J0\n"
        "solar S1 pmax50\n"
        "line L1 J0 S1 50\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    // Invalid line capacity
    write_temp_grid(path,
        "junction J0\n"
        "solar S1 pmax=50\n"
        "line L1 J0 S1 50abc\n");
    EXPECT_THROW(pg::GridLoader::load_from_file(path), std::runtime_error);

    std::remove(path.c_str());
}

// Test loading a custom equipment type registered in NodeFactory
TEST(GridLoaderTest, CustomFactoryType) {
    std::string path = "build/test_custom_grid.txt";
    write_temp_grid(path,
        "# custom type test\n"
        "junction J0\n"
        "my_node X1\n"
        "line L1 J0 X1 40\n");

    pg::NodeFactory factory = pg::NodeFactory::create_default();
    factory.register_type("my_node", create_test_custom_node);

    pg::Grid grid = pg::GridLoader::load_from_file(path, factory);
    EXPECT_EQ(grid.get_nodes().get_size(), 2u);
    EXPECT_NE(grid.find_node("X1"), nullptr);

    std::remove(path.c_str());
}
