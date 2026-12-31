#pragma once

#include "pg/model/Scenario.hpp"

#include <string>

namespace pg {

/** @brief Reads the weather from a CSV file. */
class ScenarioLoader {
public:
    /**
     * @brief Reads a CSV file and makes a Scenario.
     *
     * @param file_path Path to the CSV file.
     * @return The scenario.
     * @throws std::runtime_error If the file cannot be opened or read.
     */
    static Scenario load_from_file(const std::string& file_path);
};

}
