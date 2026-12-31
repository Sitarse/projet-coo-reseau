#include "pg/io/ScenarioLoader.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace pg {

Scenario ScenarioLoader::load_from_file(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open scenario file: " + file_path);
    }

    Scenario scenario;
    std::string line;
    bool first_line = true;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        if (first_line) {
            first_line = false;
            continue;
        }

        std::istringstream ss(line);
        std::string hour_str;
        std::string clouds_str;
        std::string wind_str;

        if (!std::getline(ss, hour_str, ';') ||
            !std::getline(ss, clouds_str, ';') ||
            !std::getline(ss, wind_str, ';')) {
            throw std::runtime_error("Invalid CSV line: " + line);
        }

        int total_hour = std::stoi(hour_str);

        StepContext step;
        step.step = static_cast<std::size_t>(total_hour);
        step.hour = total_hour % 24;
        step.day = (total_hour / 24) % 7;
        step.clouds = std::stod(clouds_str);
        step.wind_speed = std::stod(wind_str);
        step.duration = Duration(1.0);

        scenario.add_step(step);
    }

    return scenario;
}

}
