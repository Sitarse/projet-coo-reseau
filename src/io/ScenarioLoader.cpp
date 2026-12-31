#include "pg/io/ScenarioLoader.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace pg {

    Scenario ScenarioLoader::load_from_file(const std::string& fpath) {
        
        std::ifstream file(fpath);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open scenario file: " + fpath);
        }

        Scenario sc;
        std::string line;
        std::getline(file, line); // -> skip header

        int expected_hour = 0;

        while (std::getline(file, line)) {
            
            if (!line.empty() && line != "\r") {

                // Turn the char ';' into spaces so we can read more easily
                int cpt = 0;            
                for (char& c : line) {
                    if (c == ';') {
                        c = ' ';
                        cpt++;
                    }
                }

                std::istringstream ss(line);
                int total_hour = 0;
                double clouds = 0.0;
                double wind_speed = 0.0;
                char extra = 0;

                ss >> total_hour >> clouds >> wind_speed;

                if (cpt != 2 || ss.fail() || (ss >> extra)) {
                    throw std::runtime_error("Invalid CSV line");
                }
                if (total_hour != expected_hour || clouds < 0.0 || clouds > 1.0 || wind_speed < 0.0) {
                    throw std::runtime_error("Invalid scenario values");
                }

                // Convert total hour into hour of day and day of week
                StepContext step;
                step.step = total_hour;
                step.hour = total_hour % 24;
                step.day = (total_hour / 24) % 7;
                step.clouds = clouds;
                step.wind_speed = wind_speed;

                sc.add_step(step);
                expected_hour++;
            }
        }

        if (sc.is_empty()) {
            throw std::runtime_error("Scenario file is empty");
        }
        return sc;
    }
}
