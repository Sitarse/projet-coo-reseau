#pragma once

#include "pg/core/DynamicArray.hpp"
#include "pg/core/Quantity.hpp"
#include "pg/model/Consumer.hpp"
#include "pg/model/Line.hpp"
#include "pg/model/Node.hpp"
#include "pg/model/Producer.hpp"
#include "pg/model/Storage.hpp"

#include <cstddef>
#include <string>

namespace pg {

/** @brief The electrical grid. It is a tree and owns all nodes and lines. */
class Grid {
private:
    /** @brief Link to a neighbor node and the line connecting to it. */
    struct NeighborLink {
        std::size_t neighbor_index = 0; ///< Index of the neighbor in nodes.
        std::size_t line_index = 0;     ///< Index of the line in lines.
    };

    DynamicArray<Node*> nodes;    ///< All nodes (owned and deleted by Grid).
    DynamicArray<Line> lines;     ///< All lines between nodes.
    Node* root = nullptr;         ///< First junction read, root of the tree.
    std::size_t root_index = 0;   ///< Index of the root in nodes.
    bool is_valid_tree = false;   ///< True once check_tree() succeeded.

    DynamicArray<RenewableProducer*> renewables;      ///< Solar and wind producers.
    DynamicArray<DispatchableProducer*> controllables; ///< Gas and coal plants.
    DynamicArray<Consumer*> consumers;                ///< All consumers.
    DynamicArray<Storage*> storages;                  ///< All batteries.

    DynamicArray<DynamicArray<NeighborLink>> neighbors; ///< Adjacency lists built by check_tree().
    DynamicArray<int> parents;                          ///< Parent index of each node (-1 for root).

    std::size_t find_node_index(const Node* node) const;
    Power compute_subtree_power(std::size_t node_index, std::size_t parent_index);

public:
    /** @brief Makes an empty grid. */
    Grid() = default;

    /** @brief Deletes all owned nodes. */
    ~Grid();

    // Disable copy to avoid deleting the same Node pointers twice.
    Grid(const Grid&) = delete;
    Grid& operator=(const Grid&) = delete;

    /**
     * @brief Takes ownership of another grid's nodes and lines.
     *
     * @param other Grid to move from.
     */
    Grid(Grid&& other);

    /**
     * @brief Replaces this grid by moving another grid.
     *
     * @param other Grid to move from.
     * @return This grid.
     */
    Grid& operator=(Grid&& other);

    /**
     * @brief Adds a node to the grid and puts it in its category list.
     *
     * @param node Node pointer. Grid takes ownership and deletes it in ~Grid().
     * @throws std::invalid_argument If node is nullptr.
     * @throws std::runtime_error If the name is already used.
     */
    void add_node(Node* node);

    /**
     * @brief Adds a line between two existing nodes.
     *
     * @param name Name of the line.
     * @param first_node_name Name of the first node.
     * @param second_node_name Name of the second node.
     * @param capacity Max power in MW.
     * @throws std::runtime_error If the line name is duplicate or a node is unknown.
     */
    void add_line(const std::string& name, const std::string& first_node_name,
                  const std::string& second_node_name, Power capacity);

    /**
     * @brief Checks that the grid is a connected tree with no cycle.
     *
     * @throws std::runtime_error If empty, missing a junction root, disconnected or has a cycle.
     */
    void check_tree();

    /** @brief Computes the power flow on every line from the current node powers. */
    void update_line_flows();

    /** @brief Resets all nodes and sets all line flows back to 0. */
    void reset();

    /**
     * @brief Looks for a node by name.
     *
     * @param name Name to search.
     * @return Pointer to the node, or nullptr if not found.
     */
    Node* find_node(const std::string& name);

    /**
     * @brief Looks for a node by name (read only).
     *
     * @param name Name to search.
     * @return Pointer to the node, or nullptr if not found.
     */
    const Node* find_node(const std::string& name) const;

    /**
     * @brief Gets the root junction of the tree.
     *
     * @return Pointer to the root, or nullptr if there is no junction yet.
     */
    Node* get_root() const;

    /** @brief Gets all nodes in the grid. @return List of node pointers. */
    const DynamicArray<Node*>& get_nodes() const;

    /** @brief Gets all lines in the grid. @return List of lines. */
    DynamicArray<Line>& get_lines();

    /** @brief Gets all lines (read only). @return List of lines. */
    const DynamicArray<Line>& get_lines() const;

    /** @brief Gets all renewable producers (solar, wind). @return List of pointers. */
    DynamicArray<RenewableProducer*>& get_renewables();

    /** @brief Gets all renewable producers (read only). @return List of pointers. */
    const DynamicArray<RenewableProducer*>& get_renewables() const;

    /** @brief Gets all controllable producers (gas, coal). @return List of pointers. */
    DynamicArray<DispatchableProducer*>& get_controllables();

    /** @brief Gets all controllable producers (read only). @return List of pointers. */
    const DynamicArray<DispatchableProducer*>& get_controllables() const;

    /** @brief Gets all consumers. @return List of pointers. */
    DynamicArray<Consumer*>& get_consumers();

    /** @brief Gets all consumers (read only). @return List of pointers. */
    const DynamicArray<Consumer*>& get_consumers() const;

    /** @brief Gets all storage nodes (batteries). @return List of pointers. */
    DynamicArray<Storage*>& get_storages();

    /** @brief Gets all storage nodes (read only). @return List of pointers. */
    const DynamicArray<Storage*>& get_storages() const;

    /**
     * @brief Gets the direct children of a node in the validated tree (used to draw the tree).
     *
     * @param node Parent node.
     * @return List of child pointers.
     */
    DynamicArray<const Node*> get_children_of(const Node* node) const;

    /**
     * @brief Counts how many lines are currently overloaded (tau > 1).
     *
     * @return Number of overloaded lines.
     */
    std::size_t count_overloaded_lines() const;
};

}
