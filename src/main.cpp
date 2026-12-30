#include "pg/core/Quantity.hpp"
#include "pg/core/DynamicArray.hpp"
#include "pg/core/ParamMap.hpp"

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

    pg::DynamicArray<pg::Power> powers;
    powers.add(pg::Power(15.0));
    powers.add(pg::Power(27.0));

    std::cout << "Powers (" << powers.get_size() << "): ";
    for (pg::Power i : powers) {
        std::cout << i << "  ";
    }
    std::cout << '\n';

    pg::ParamMap params;
    params.set("pmax", "60");
    params.set("priorite", "2");
    std::cout << "Param pmax=" << params.get_number("pmax")
              << " priorite=" << params.get_int("priorite") << '\n';
    
    return 0;
}