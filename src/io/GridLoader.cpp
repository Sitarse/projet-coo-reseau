#include "pg/io/GridLoader.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace pg {

static double parse_number(const std::string& text, int line_number) {
    try {
        std::size_t used = 0;
        double value = std::stod(text, &used);
        if (used == text.size()) {
            return value;
        }
    } catch (const std::exception&) {
    }
    throw std::runtime_error("Line " + std::to_string(line_number) + ": invalid number '" + text + "'");
}

Grid GridLoader::load_from_file(const std::string& file_path) {
    NodeFactory factory = NodeFactory::create_default();
    return load_from_file(file_path, factory);
}

Grid GridLoader::load_from_file(const std::string& file_path, const NodeFactory& factory) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open grid file: " + file_path);
    }

    Grid grid;
    std::string raw_line;
    int line_number = 0;

    while (std::getline(file, raw_line)) {
        line_number++;

        // Remove Windows '\r' at end of line if present.
        if (!raw_line.empty() && raw_line.back() == '\r') {
            raw_line.pop_back();
        }

        std::istringstream ss(raw_line);
        std::string type;
        if (!(ss >> type)) {
            // Blank line.
            continue;
        }
        if (type[0] == '#') {
            // Comment line.
            continue;
        }

        std::string name;
        if (!(ss >> name)) {
            throw std::runtime_error("Line " + std::to_string(line_number) + ": missing name");
        }

        if (type == "line") {
            std::string first_node;
            std::string second_node;
            std::string capacity_text;
            std::string extra;

            if (!(ss >> first_node >> second_node >> capacity_text) || (ss >> extra)) {
                throw std::runtime_error("Line " + std::to_string(line_number) + ": invalid line format");
            }

            double capacity = parse_number(capacity_text, line_number);
            try {
                grid.add_line(name, first_node, second_node, Power(capacity));
            } catch (const std::exception& e) {
                throw std::runtime_error("Line " + std::to_string(line_number) + ": " + e.what());
            }
        } else {
            // Read key=value parameters for this node.
            ParamMap params;
            std::string token;
            while (ss >> token) {
                std::size_t eq_pos = token.find('=');
                if (eq_pos == std::string::npos || eq_pos == 0 || eq_pos + 1 >= token.size()) {
                    throw std::runtime_error("Line " + std::to_string(line_number) + ": invalid parameter '" + token + "'");
                }
                std::string key = token.substr(0, eq_pos);
                std::string value = token.substr(eq_pos + 1);
                params.set(key, value);
            }

            Node* node = nullptr;
            try {
                node = factory.create(type, name, params);
                grid.add_node(node);
            } catch (const std::exception& e) {
                delete node;
                throw std::runtime_error("Line " + std::to_string(line_number) + ": " + e.what());
            }
        }
    }

    grid.check_tree();
    return grid;
}

}
