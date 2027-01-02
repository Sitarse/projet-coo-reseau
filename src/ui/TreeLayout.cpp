#include "pg/ui/TreeLayout.hpp"

#include <cstddef>

namespace pg {

int TreeLayout::compute_max_depth(const Grid& grid, const Node* node, int depth) {
    DynamicArray<const Node*> children = grid.get_children_of(node);
    int max_depth = depth;

    for (std::size_t i = 0; i < children.get_size(); ++i) {
        int child_depth = compute_max_depth(grid, children[i], depth + 1);
        if (child_depth > max_depth) {
            max_depth = child_depth;
        }
    }
    return max_depth;
}

int TreeLayout::count_leaves(const Grid& grid, const Node* node) {
    DynamicArray<const Node*> children = grid.get_children_of(node);
    if (children.is_empty()) {
        return 1;
    }

    int total = 0;
    for (std::size_t i = 0; i < children.get_size(); ++i) {
        total += count_leaves(grid, children[i]);
    }
    return total;
}

void TreeLayout::place_subtree(const Grid& grid, const Node* node, int depth, int max_depth,
                               float left, float right, LayoutArea area,
                               DynamicArray<NodePosition>& positions) {
    // Center the node horizontally inside its allocated slice
    float x = (left + right) / 2.0f;

    // Place the node vertically according to its depth in the tree
    float y = (area.top + area.bottom) / 2.0f;
    if (max_depth > 0) {
        y = area.top + static_cast<float>(depth) * (area.bottom - area.top) / static_cast<float>(max_depth);
    }

    NodePosition pos;
    pos.node = node;
    pos.x = x;
    pos.y = y;
    positions.add(pos);

    DynamicArray<const Node*> children = grid.get_children_of(node);
    if (children.is_empty()) {
        return;
    }

    // Give each child a horizontal width proportional to its number of leaves
    int total_leaves = 0;
    for (std::size_t i = 0; i < children.get_size(); ++i) {
        total_leaves += count_leaves(grid, children[i]);
    }

    float current_left = left;
    float total_width = right - left;

    for (std::size_t i = 0; i < children.get_size(); ++i) {
        int child_leaves = count_leaves(grid, children[i]);
        float child_width = total_width * static_cast<float>(child_leaves) / static_cast<float>(total_leaves);

        place_subtree(grid, children[i], depth + 1, max_depth,
                      current_left, current_left + child_width, area, positions);
        current_left += child_width;
    }
}

DynamicArray<NodePosition> TreeLayout::compute(const Grid& grid, LayoutArea area) {
    DynamicArray<NodePosition> positions;
    const Node* root = grid.get_root();
    if (root == nullptr) {
        return positions;
    }

    int max_depth = compute_max_depth(grid, root, 0);
    place_subtree(grid, root, 0, max_depth, area.left, area.right, area, positions);
    return positions;
}

const NodePosition* TreeLayout::find_position(const DynamicArray<NodePosition>& positions,
                                              const Node* node) {
    if (node == nullptr) {
        return nullptr;
    }

    for (std::size_t i = 0; i < positions.get_size(); ++i) {
        if (positions[i].node == node) {
            return &positions[i];
        }
    }
    return nullptr;
}

}
