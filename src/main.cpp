#include <iostream>
#include <string>

int main() {
    std::string grid_path = "data/reseau.txt";
    std::string scenario_path = "data/scenario.csv";

    std::cout << "PowerGrid Simulator\n"
              << "Grid: " << grid_path << '\n'
              << "Scenario: " << scenario_path << '\n';

    return 0;
}