#include "pg/core/Quantity.hpp"

#include <iostream>
#include <string>

int main() {
    std::string grid_path = "data/reseau.txt";
    std::string scenario_path = "data/scenario.csv";

    pg::Power power(50.0);
    pg::Duration one_hour(1.0);
    pg::Energy energy = power * one_hour;

    std::cout << "PowerGrid Simulator\n"
              << "Grid: " << grid_path << '\n'
              << "Scenario: " << scenario_path << '\n'
              << "Check: " << power << " * " << one_hour << " = " << energy << '\n';

    return 0;
}