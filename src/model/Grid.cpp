#include "pg/model/Grid.hpp"

#include <stdexcept>

namespace pg {

Grid::~Grid() {
    for (std::size_t i = 0; i < nodes.get_size(); ++i) {
        delete nodes[i];
    }
}

Grid::Grid(Grid&& other) {
    nodes = other.nodes;
    lines = other.lines;
    root = other.root;
    root_index = other.root_index;
    is_valid_tree = other.is_valid_tree;
    renewables = other.renewables;
    controllables = other.controllables;
    consumers = other.consumers;
    storages = other.storages;
    neighbors = other.neighbors;
    parents = other.parents;

    // Clear other's node list so its destructor will not delete our nodes.
    other.nodes.clear();
    other.root = nullptr;
    other.root_index = 0;
    other.is_valid_tree = false;
}

Grid& Grid::operator=(Grid&& other) {
    if (this == &other) {
        return *this;
    }

    // Free our current nodes before taking ownership of other's nodes.
    for (std::size_t i = 0; i < nodes.get_size(); ++i) {
        delete nodes[i];
    }

    nodes = other.nodes;
    lines = other.lines;
    root = other.root;
    root_index = other.root_index;
    is_valid_tree = other.is_valid_tree;
    renewables = other.renewables;
    controllables = other.controllables;
    consumers = other.consumers;
    storages = other.storages;
    neighbors = other.neighbors;
    parents = other.parents;

    other.nodes.clear();
    other.root = nullptr;
    other.root_index = 0;
    other.is_valid_tree = false;
    return *this;
}

void Grid::add_node(Node* node) {
    if (node == nullptr) {
        throw std::invalid_argument("Cannot add a null node to the grid");
    }
    if (find_node(node->get_name()) != nullptr) {
        throw std::runtime_error("Duplicate node name '" + node->get_name() + "'");
    }

    std::size_t index = nodes.get_size();
    node->set_file_order(static_cast<int>(index));

    // The first junction read becomes the root of the tree.
    if (root == nullptr && node->get_role() == NodeRole::Junction) {
        root = node;
        root_index = index;
    }

    // Put a pointer in the matching category list for strategies.
    if (RenewableProducer* p = dynamic_cast<RenewableProducer*>(node)) {
        renewables.add(p);
    } else if (DispatchableProducer* p = dynamic_cast<DispatchableProducer*>(node)) {
        controllables.add(p);
    } else if (Consumer* c = dynamic_cast<Consumer*>(node)) {
        consumers.add(c);
    } else if (Storage* s = dynamic_cast<Storage*>(node)) {
        storages.add(s);
    }

    nodes.add(node);
    is_valid_tree = false;
}

void Grid::add_line(const std::string& name, const std::string& first_node_name,
                    const std::string& second_node_name, Power capacity) {
    for (std::size_t i = 0; i < lines.get_size(); ++i) {
        if (lines[i].get_name() == name) {
            throw std::runtime_error("Duplicate line name '" + name + "'");
        }
    }

    Node* first = find_node(first_node_name);
    if (first == nullptr) {
        throw std::runtime_error("Unknown node '" + first_node_name + "' in line '" + name + "'");
    }
    Node* second = find_node(second_node_name);
    if (second == nullptr) {
        throw std::runtime_error("Unknown node '" + second_node_name + "' in line '" + name + "'");
    }

    lines.add(Line(name, first, second, capacity));
    is_valid_tree = false;
}

void Grid::check_tree() {
    std::size_t n = nodes.get_size();
    if (n == 0) {
        throw std::runtime_error("Grid is empty");
    }
    if (root == nullptr) {
        throw std::runtime_error("Grid has no junction node for root");
    }

    // Build adjacency lists (undirected graph).
    neighbors.clear();
    for (std::size_t i = 0; i < n; ++i) {
        neighbors.add(DynamicArray<NeighborLink>());
    }

    for (std::size_t i = 0; i < lines.get_size(); ++i) {
        std::size_t u = find_node_index(lines[i].get_start_node());
        std::size_t v = find_node_index(lines[i].get_end_node());

        NeighborLink to_v;
        to_v.neighbor_index = v;
        to_v.line_index = i;
        neighbors[u].add(to_v);

        NeighborLink to_u;
        to_u.neighbor_index = u;
        to_u.line_index = i;
        neighbors[v].add(to_u);
    }

    // DFS from the root to detect cycles and check that every node is reachable.
    DynamicArray<bool> visited(n);
    parents.clear();
    for (std::size_t i = 0; i < n; ++i) {
        visited.add(false);
        parents.add(-1);
    }

    DynamicArray<std::size_t> stack;
    stack.add(root_index);
    visited[root_index] = true;
    std::size_t visited_count = 0;

    while (!stack.is_empty()) {
        std::size_t u = stack[stack.get_size() - 1];
        stack.remove_last();
        visited_count++;

        for (std::size_t i = 0; i < neighbors[u].get_size(); ++i) {
            std::size_t v = neighbors[u][i].neighbor_index;

            // Ignore the edge going back to the parent.
            if (static_cast<int>(v) == parents[u]) {
                continue;
            }
            if (visited[v]) {
                throw std::runtime_error("Grid contains a cycle");
            }

            visited[v] = true;
            parents[v] = static_cast<int>(u);
            stack.add(v);
        }
    }

    if (visited_count != n) {
        throw std::runtime_error("Grid is not connected");
    }
    if (lines.get_size() != n - 1) {
        throw std::runtime_error("Grid contains a cycle");
    }

    is_valid_tree = true;
}

void Grid::update_line_flows() {
    if (!is_valid_tree) {
        check_tree();
    }
    // Use nodes.get_size() as a dummy parent index for the root.
    compute_subtree_power(root_index, nodes.get_size());
}

void Grid::reset() {
    for (std::size_t i = 0; i < nodes.get_size(); ++i) {
        nodes[i]->reset();
    }
    for (std::size_t i = 0; i < lines.get_size(); ++i) {
        lines[i].set_flow(Power(0.0));
    }
}

Node* Grid::find_node(const std::string& name) {
    for (std::size_t i = 0; i < nodes.get_size(); ++i) {
        if (nodes[i]->get_name() == name) {
            return nodes[i];
        }
    }
    return nullptr;
}

const Node* Grid::find_node(const std::string& name) const {
    for (std::size_t i = 0; i < nodes.get_size(); ++i) {
        if (nodes[i]->get_name() == name) {
            return nodes[i];
        }
    }
    return nullptr;
}

Node* Grid::get_root() const {
    return root;
}

const DynamicArray<Node*>& Grid::get_nodes() const {
    return nodes;
}

DynamicArray<Line>& Grid::get_lines() {
    return lines;
}

const DynamicArray<Line>& Grid::get_lines() const {
    return lines;
}

DynamicArray<RenewableProducer*>& Grid::get_renewables() {
    return renewables;
}

const DynamicArray<RenewableProducer*>& Grid::get_renewables() const {
    return renewables;
}

DynamicArray<DispatchableProducer*>& Grid::get_controllables() {
    return controllables;
}

const DynamicArray<DispatchableProducer*>& Grid::get_controllables() const {
    return controllables;
}

DynamicArray<Consumer*>& Grid::get_consumers() {
    return consumers;
}

const DynamicArray<Consumer*>& Grid::get_consumers() const {
    return consumers;
}

DynamicArray<Storage*>& Grid::get_storages() {
    return storages;
}

const DynamicArray<Storage*>& Grid::get_storages() const {
    return storages;
}

DynamicArray<const Node*> Grid::get_children_of(const Node* node) const {
    DynamicArray<const Node*> children;
    if (!is_valid_tree || node == nullptr) {
        return children;
    }

    std::size_t u = find_node_index(node);
    if (u >= nodes.get_size()) {
        return children;
    }

    for (std::size_t i = 0; i < neighbors[u].get_size(); ++i) {
        std::size_t v = neighbors[u][i].neighbor_index;
        if (parents[v] == static_cast<int>(u)) {
            children.add(nodes[v]);
        }
    }
    return children;
}

std::size_t Grid::count_overloaded_lines() const {
    std::size_t count = 0;
    for (std::size_t i = 0; i < lines.get_size(); ++i) {
        if (lines[i].is_overloaded()) {
            count++;
        }
    }
    return count;
}

std::size_t Grid::find_node_index(const Node* node) const {
    for (std::size_t i = 0; i < nodes.get_size(); ++i) {
        if (nodes[i] == node) {
            return i;
        }
    }
    return nodes.get_size();
}

Power Grid::compute_subtree_power(std::size_t node_index, std::size_t parent_index) {
    // Sum this node's power with the net power of all child subtrees.
    Power total = nodes[node_index]->get_power();

    for (std::size_t i = 0; i < neighbors[node_index].get_size(); ++i) {
        const NeighborLink& link = neighbors[node_index][i];
        if (link.neighbor_index == parent_index) {
            continue;
        }
        Power child_power = compute_subtree_power(link.neighbor_index, node_index);
        lines[link.line_index].set_flow(child_power);
        total += child_power;
    }

    return total;
}

}
