#include "pg/model/Node.hpp"

#include <stdexcept>

namespace pg {

Node::Node(std::string name, int file_order) {
    if (name.empty()) {
        throw std::invalid_argument("Node name cannot be empty");
    }
    this->name = name;
    this->file_order = file_order;
}

const std::string& Node::get_name() const {
    return name;
}

int Node::get_file_order() const {
    return file_order;
}

void Node::set_file_order(int file_order) {
    this->file_order = file_order;
}

}
