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

class Grid {
private:
    struct NeighborLink {
        std::size_t neighbor_index = 0;
        std::size_t line_index = 0;
    };

    DynamicArray<Node*> nodes;
    DynamicArray<Line> lines;
    Node* root = nullptr;
    std::size_t root_index = 0;
    bool is_valid_tree = false;

    DynamicArray<RenewableProducer*> renewables;
    DynamicArray<DispatchableProducer*> controllables;
    DynamicArray<Consumer*> consumers;
    DynamicArray<Storage*> storages;

    DynamicArray<DynamicArray<NeighborLink>> neighbors;
    DynamicArray<int> parents;

    std::size_t find_node_index(const Node* node) const;
    Power compute_subtree_power(std::size_t node_index, std::size_t parent_index);

public:
    Grid() = default;
    ~Grid();

    // Disable copy to avoid deleting the same Node pointers twice.
    Grid(const Grid&) = delete;
    Grid& operator=(const Grid&) = delete;

    // Allow moving a Grid (for example when returning it from GridLoader).
    Grid(Grid&& other);
    Grid& operator=(Grid&& other);

    // Takes ownership of node (Grid deletes it in ~Grid()).
    void add_node(Node* node);

    void add_line(const std::string& name, const std::string& first_node_name,
                  const std::string& second_node_name, Power capacity);

    void check_tree();
    void update_line_flows();
    void reset();

    Node* find_node(const std::string& name);
    const Node* find_node(const std::string& name) const;
    Node* get_root() const;

    const DynamicArray<Node*>& get_nodes() const;
    DynamicArray<Line>& get_lines();
    const DynamicArray<Line>& get_lines() const;

    DynamicArray<RenewableProducer*>& get_renewables();
    const DynamicArray<RenewableProducer*>& get_renewables() const;

    DynamicArray<DispatchableProducer*>& get_controllables();
    const DynamicArray<DispatchableProducer*>& get_controllables() const;

    DynamicArray<Consumer*>& get_consumers();
    const DynamicArray<Consumer*>& get_consumers() const;

    DynamicArray<Storage*>& get_storages();
    const DynamicArray<Storage*>& get_storages() const;

    DynamicArray<const Node*> get_children_of(const Node* node) const;
    std::size_t count_overloaded_lines() const;
};

}
