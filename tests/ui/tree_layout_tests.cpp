#include "pg/ui/TreeLayout.hpp"

#include "pg/io/GridLoader.hpp"
#include "pg/model/Junction.hpp"

#include <cmath>
#include <cstddef>
#include <gtest/gtest.h>

// Test layout on the default grid (11 nodes)
TEST(TreeLayoutTest, DefaultGridPositions) {
    pg::Grid grid = pg::GridLoader::load_from_file("data/reseau.txt");
    pg::LayoutArea area;
    area.left = 60.0f;
    area.right = 665.0f;
    area.top = 145.0f;
    area.bottom = 595.0f;

    pg::DynamicArray<pg::NodePosition> positions = pg::TreeLayout::compute(grid, area);

    // Every node in the grid should get a position
    ASSERT_EQ(positions.get_size(), 11u);

    // All positions must stay inside the drawing area
    for (std::size_t i = 0; i < positions.get_size(); ++i) {
        EXPECT_NE(positions[i].node, nullptr);
        EXPECT_GE(positions[i].x, area.left);
        EXPECT_LE(positions[i].x, area.right);
        EXPECT_GE(positions[i].y, area.top);
        EXPECT_LE(positions[i].y, area.bottom);
    }

    // Check vertical order: J0 (root) above J1/J2, which are above leaves
    const pg::NodePosition* j0 = pg::TreeLayout::find_position(positions, grid.find_node("J0"));
    const pg::NodePosition* j1 = pg::TreeLayout::find_position(positions, grid.find_node("J1"));
    const pg::NodePosition* j2 = pg::TreeLayout::find_position(positions, grid.find_node("J2"));
    const pg::NodePosition* s1 = pg::TreeLayout::find_position(positions, grid.find_node("S1"));
    const pg::NodePosition* h1 = pg::TreeLayout::find_position(positions, grid.find_node("H1"));

    ASSERT_NE(j0, nullptr);
    ASSERT_NE(j1, nullptr);
    ASSERT_NE(j2, nullptr);
    ASSERT_NE(s1, nullptr);
    ASSERT_NE(h1, nullptr);

    EXPECT_LT(j0->y, j1->y);
    EXPECT_LT(j0->y, j2->y);
    EXPECT_LT(j1->y, s1->y);
    EXPECT_LT(j2->y, h1->y);

    // No two nodes should be at the exact same position
    for (std::size_t i = 0; i < positions.get_size(); ++i) {
        for (std::size_t j = i + 1; j < positions.get_size(); ++j) {
            float dx = positions[i].x - positions[j].x;
            float dy = positions[i].y - positions[j].y;
            float dist = std::sqrt(dx * dx + dy * dy);
            EXPECT_GT(dist, 1.0f);
        }
    }
}

// Test single-node grid (only one junction, depth 0)
TEST(TreeLayoutTest, SingleNodeGrid) {
    pg::Grid grid;
    grid.add_node(new pg::Junction("J0"));
    grid.check_tree();

    pg::LayoutArea area;
    area.left = 100.0f;
    area.right = 500.0f;
    area.top = 100.0f;
    area.bottom = 400.0f;

    pg::DynamicArray<pg::NodePosition> positions = pg::TreeLayout::compute(grid, area);

    ASSERT_EQ(positions.get_size(), 1u);
    EXPECT_FLOAT_EQ(positions[0].x, 300.0f);
    EXPECT_FLOAT_EQ(positions[0].y, 250.0f);
}

// Test empty grid returns no positions
TEST(TreeLayoutTest, EmptyGrid) {
    pg::Grid grid;
    pg::LayoutArea area;

    pg::DynamicArray<pg::NodePosition> positions = pg::TreeLayout::compute(grid, area);
    EXPECT_TRUE(positions.is_empty());
    EXPECT_EQ(pg::TreeLayout::find_position(positions, nullptr), nullptr);
}
