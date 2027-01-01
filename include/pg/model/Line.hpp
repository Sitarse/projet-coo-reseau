#pragma once

#include "pg/core/Quantity.hpp"

#include <string>

namespace pg {

class Node;

/** @brief A power line between two nodes, with a max capacity. */
class Line {
private:
    std::string name;           ///< Name of the line, like L1.
    Node* start_node = nullptr; ///< First end of the line.
    Node* end_node = nullptr;   ///< Second end of the line.
    Power capacity;             ///< Max power in MW.
    Power flow;                 ///< Power going through the line now.

public:
    /** @brief Makes an empty line. */
    Line() = default;

    /**
     * @brief Makes a line between two nodes.
     *
     * @param name Name in the file.
     * @param start_node First node.
     * @param end_node Second node.
     * @param capacity Max power in MW.
     * @throws std::invalid_argument If name is empty, nodes are invalid or capacity <= 0.
     */
    Line(std::string name, Node* start_node, Node* end_node, Power capacity);

    /**
     * @brief Gets the name of the line.
     *
     * @return The name, like L2.
     */
    const std::string& get_name() const;

    /**
     * @brief Gets the first node.
     *
     * @return Pointer to the first node.
     */
    Node* get_start_node() const;

    /**
     * @brief Gets the second node.
     *
     * @return Pointer to the second node.
     */
    Node* get_end_node() const;

    /**
     * @brief Gets the max capacity.
     *
     * @return Capacity in MW.
     */
    Power get_capacity() const;

    /**
     * @brief Gets the power going through the line now.
     *
     * @return Flow in MW (always >= 0).
     */
    Power get_flow() const;

    /**
     * @brief Gets the load ratio (flow / capacity).
     *
     * @return Ratio tau. Above 1 means overloaded.
     */
    double get_load_ratio() const;

    /**
     * @brief Is the line overloaded?
     *
     * @return True if get_load_ratio() > 1.
     */
    bool is_overloaded() const;

    /**
     * @brief Sets the current flow. Stored as a positive value.
     *
     * @param power Power going through the line.
     */
    void set_flow(Power power);
};

}
