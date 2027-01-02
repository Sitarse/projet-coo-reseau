#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/model/Grid.hpp"
#include "pg/model/Node.hpp"

namespace pg {

/** @brief Screen position of one node in the tree view. */
struct NodePosition {
    const Node* node = nullptr; ///< Pointer to the node.
    float x = 0.0f; ///< Horizontal position in pixels.
    float y = 0.0f; ///< Vertical position in pixels.
};

/** @brief Rectangular area where the tree is drawn. */
struct LayoutArea {
    float left = 60.0f; ///< Left border in pixels.
    float right = 665.0f; ///< Right border in pixels.
    float top = 145.0f; ///< Top border in pixels.
    float bottom = 595.0f; ///< Bottom border in pixels.
};

/** @brief Computes (x, y) positions for all nodes of a tree-shaped grid. */
class TreeLayout {
private:
    static int compute_max_depth(const Grid& grid, const Node* node, int depth);
    static int count_leaves(const Grid& grid, const Node* node);
    static void place_subtree(const Grid& grid, const Node* node, int depth, int max_depth,
                              float left, float right, LayoutArea area,
                              DynamicArray<NodePosition>& positions);

public:
    /**
     * @brief Computes top-down (x, y) positions for all nodes in the grid.
     *
     * @param grid Validated tree grid.
     * @param area Drawing area in pixels.
     * @return List of node positions, or empty if the grid has no root.
     */
    static DynamicArray<NodePosition> compute(const Grid& grid, LayoutArea area);

    /**
     * @brief Finds the position of a specific node in a computed layout.
     *
     * @param positions List returned by compute().
     * @param node Node pointer to search for.
     * @return Pointer to the matching NodePosition, or nullptr if not found.
     */
    static const NodePosition* find_position(const DynamicArray<NodePosition>& positions,
                                             const Node* node);
};

}
