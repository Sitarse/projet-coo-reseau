#include "pg/io/GridLoader.hpp"
#include "pg/io/ScenarioLoader.hpp"
#include "pg/ui/App.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    std::string grid_path = "data/reseau.txt";
    std::string scenario_path = "data/scenario.csv";

    if (argc > 1) {
        grid_path = argv[1];
    }
    if (argc > 2) {
        scenario_path = argv[2];
    }

    try {
        pg::Grid grid = pg::GridLoader::load_from_file(grid_path);
        pg::Scenario scenario = pg::ScenarioLoader::load_from_file(scenario_path);

        std::cout << "Loaded grid: " << grid.get_nodes().get_size() << " nodes, "
                  << grid.get_lines().get_size() << " lines\n";
        std::cout << "Loaded scenario: " << scenario.get_size() << " steps\n";

        pg::App app(grid);
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
