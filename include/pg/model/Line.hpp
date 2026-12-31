#pragma once

#include "pg/core/Quantity.hpp"

#include <string>

namespace pg {

class Node;

class Line {
private:
    std::string name;
    Node* start_node = nullptr;
    Node* end_node = nullptr;
    Power capacity;
    Power flow;

public:
    Line() = default;
    Line(std::string name, Node* start_node, Node* end_node, Power capacity);

    const std::string& get_name() const;
    Node* get_start_node() const;
    Node* get_end_node() const;
    Power get_capacity() const;
    Power get_flow() const;
    double get_load_ratio() const;
    bool is_overloaded() const;
    void set_flow(Power power);
};

}
