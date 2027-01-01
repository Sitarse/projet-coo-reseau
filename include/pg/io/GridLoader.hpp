#pragma once

#include "pg/io/NodeFactory.hpp"
#include "pg/model/Grid.hpp"

#include <string>

namespace pg {

/** @brief Reads a grid description file (like data/reseau.txt) and builds a validated Grid. */
class GridLoader {
public:
    /**
     * @brief Reads a grid file using the default NodeFactory.
     *
     * @param file_path Path to the grid text file.
     * @return The loaded and validated Grid.
     * @throws std::runtime_error If the file cannot be opened, has invalid lines, or is not a tree.
     */
    static Grid load_from_file(const std::string& file_path);

    /**
     * @brief Reads a grid file using a custom NodeFactory.
     *
     * @param file_path Path to the grid text file.
     * @param factory Factory used to create nodes from type keywords.
     * @return The loaded and validated Grid.
     * @throws std::runtime_error If the file cannot be opened, has invalid lines, or is not a tree.
     */
    static Grid load_from_file(const std::string& file_path, const NodeFactory& factory);
};

}
