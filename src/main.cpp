#include "pg/core/Quantity.hpp"
#include "pg/core/DynamicArray.hpp"
#include "pg/core/ParamMap.hpp"
#include "pg/model/Junction.hpp"

#include <iostream>
#include <string>
#include <pg/model/RenewablePlants.hpp>

int main() {
    std::string grid_path = "data/reseau.txt";
    std::string scenario_path = "data/scenario.csv";

    // Quantity
    pg::Power power(50.0);
    pg::Duration one_hour(1.0);
    pg::Energy energy = power * one_hour;

    std::cout << "PowerGrid Simulator\n"
              << "Grid: " << grid_path << '\n'
              << "Scenario: " << scenario_path << '\n'
              << "Check: " << power << " * " << one_hour << " = " << energy << '\n';

    // DynamicArray
    pg::DynamicArray<pg::Power> powers;
    powers.add(pg::Power(15.0));
    powers.add(pg::Power(27.0));

    std::cout << "Powers (" << powers.get_size() << "): ";
    for (pg::Power i : powers) {
        std::cout << i << "  ";
    }
    std::cout << '\n';

    // ParamMap
    pg::ParamMap params;
    params.set("pmax", "60");
    params.set("priorite", "2");
    std::cout << "Param pmax=" << params.get_number("pmax")
              << " priorite=" << params.get_int("priorite") << '\n';

    // Junction
    pg::Junction j0("J0");
    std::cout << j0.get_details() << '\n';

    // SolarPlant & WindTurbine
    pg::StepContext step;
    step.hour = 12;
    step.clouds = 0.5;
    step.wind_speed = 7.5;

    pg::SolarPlant s1("S1", pg::Power(50.0));
    pg::WindTurbine w1("W1", pg::Power(40.0));
    s1.start_step(step);
    w1.start_step(step);
    std::cout << s1.get_details() << '\n' << w1.get_details() << '\n';

    return 0;
}
