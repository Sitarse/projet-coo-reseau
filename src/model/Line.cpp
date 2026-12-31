#include "pg/model/Line.hpp"

#include <stdexcept>

namespace pg {

Line::Line(std::string name, Node* start_node, Node* end_node, Power capacity) {
    if (name.empty()) {
        throw std::invalid_argument("Line name cannot be empty");
    }
    if (start_node == nullptr || end_node == nullptr || start_node == end_node) {
        throw std::invalid_argument("Invalid endpoints for line '" + name + "'");
    }
    if (capacity <= Power(0.0)) {
        throw std::invalid_argument("Line capacity must be positive");
    }

    this->name = name;
    this->start_node = start_node;
    this->end_node = end_node;
    this->capacity = capacity;
    this->flow = Power(0.0);
}

const std::string& Line::get_name() const {
    return name;
}

Node* Line::get_start_node() const {
    return start_node;
}

Node* Line::get_end_node() const {
    return end_node;
}

Power Line::get_capacity() const {
    return capacity;
}

Power Line::get_flow() const {
    return flow;
}

double Line::get_load_ratio() const {
    return flow / capacity;
}

bool Line::is_overloaded() const {
    return get_load_ratio() > 1.0;
}

void Line::set_flow(Power power) {
    // Store flow as a positive magnitude.
    if (power.get_value() < 0.0) {
        flow = -power;
    } else {
        flow = power;
    }
}

}
