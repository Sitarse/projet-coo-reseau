#include "pg/core/DynamicArray.hpp"
#include "pg/core/ParamMap.hpp"
#include "pg/core/Quantity.hpp"
#include "pg/io/GridLoader.hpp"
#include "pg/io/ScenarioLoader.hpp"
#include "pg/model/Junction.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/model/ThermalPlants.hpp"
#include "pg/sim/Strategy.hpp"

#include <iostream>
#include <string>

int main() {
    std::string grid_path = "data/reseau.txt";
    std::string scenario_path = "data/scenario.csv";

    std::cout << "PowerGrid Simulator" << std::endl;
    std::cout << "Grid: " << grid_path << std::endl;
    std::cout << "Scenario: " << scenario_path << "\n" << std::endl;

    // Test Quantity
    pg::Power power(50.0);
    pg::Duration one_hour(1.0);
    pg::Energy energy = power * one_hour;
    std::cout << "Energy: " << power << " * " << one_hour << " = " << energy << std::endl;

    // Test DynamicArray
    pg::DynamicArray<pg::Power> powers;
    powers.add(pg::Power(15.0));
    powers.add(pg::Power(27.0));

    std::cout << "Powers (" << powers.get_size() << "): ";
    for (pg::Power p : powers) {
        std::cout << p << " ";
    }
    std::cout << std::endl;

    // Test ParamMap
    pg::ParamMap params;
    params.set("pmax", "60");
    params.set("priorite", "2");
    std::cout << "Param pmax=" << params.get_number("pmax") << ", priorite=" << params.get_int("priorite") << "\n" << std::endl;

    // Test Junction
    pg::Junction j0("J0");
    std::cout << j0.get_details() << "\n" << std::endl;

    // Test renewables
    pg::StepContext step;
    step.hour = 12;
    step.clouds = 0.5;
    step.wind_speed = 7.5;

    pg::SolarPlant s1("SolarPlant", pg::Power(50.0));
    pg::WindTurbine w1("WindTurbine", pg::Power(40.0));
    s1.start_step(step);
    w1.start_step(step);

    std::cout << s1.get_details() << std::endl;
    std::cout << w1.get_details() << "\n" << std::endl;

    // Test thermal plants
    pg::GasPlant g1("GasPlant", pg::Power(60.0), 20.0, 90.0, 0.4, pg::Power(0.0));
    pg::CoalPlant c1("CoalPlant", pg::Power(30.0), 5.0, 40.0, 0.95, pg::Power(10.0));
    g1.start_step(step);
    c1.start_step(step);
    g1.set_power(pg::Power(35.0), one_hour);
    c1.set_power(pg::Power(15.0), one_hour);

    std::cout << g1.get_details() << std::endl;
    std::cout << "Cost: " << g1.get_cost(one_hour) << ", CO2: " << g1.get_emissions(one_hour) << "\n" << std::endl;

    std::cout << c1.get_details() << std::endl;
    std::cout << "Cost: " << c1.get_cost(one_hour) << ", CO2: " << c1.get_emissions(one_hour) << "\n" << std::endl;

    // Test scenario loading
    pg::Scenario sc = pg::ScenarioLoader::load_from_file(scenario_path);
    std::cout << "Scenario hours: " << sc.get_size() << std::endl;
    std::cout << "Hour 0: clouds=" << sc.at(0).clouds << ", wind=" << sc.at(0).wind_speed << " m/s" << std::endl;
    std::cout << "Hour 167: clouds=" << sc.at(167).clouds << ", wind=" << sc.at(167).wind_speed << " m/s\n" << std::endl;

    // Test strategy on the real grid (hour 0)
    pg::Grid grid = pg::GridLoader::load_from_file(grid_path);
    for (pg::Node* node : grid.get_nodes()) {
        node->start_step(sc.at(0));
    }

    // Test S1
    pg::EconomicStrategy strat1;
    strat1.dispatch(grid, sc.at(0));

    std::cout << "Strategy: " << strat1.get_name() << std::endl;
    std::cout << "GasPlant: " << grid.find_node("G1")->get_power() << std::endl;
    std::cout << "CoalPlant: " << grid.find_node("C1")->get_power() << std::endl;
    std::cout << "Battery: " << grid.find_node("B1")->get_power() << "\n" << std::endl;

    // Test S2
    for (pg::Node* node : grid.get_nodes()) {
        node->start_step(sc.at(0));
    }

    pg::LowCarbonStrategy strat2;
    strat2.dispatch(grid, sc.at(0));

    std::cout << "Strategy: " << strat2.get_name() << std::endl;
    std::cout << "GasPlant: " << grid.find_node("G1")->get_power() << std::endl;
    std::cout << "CoalPlant: " << grid.find_node("C1")->get_power() << std::endl;
    std::cout << "Battery: " << grid.find_node("B1")->get_power() << "\n" << std::endl;

    // Test S3
    for (pg::Node* node : grid.get_nodes()) {
        node->start_step(sc.at(0));
    }

    pg::SmoothStrategy strat3;
    strat3.dispatch(grid, sc.at(0));

    std::cout << "Strategy: " << strat3.get_name() << std::endl;
    std::cout << "GasPlant: " << grid.find_node("G1")->get_power() << std::endl;
    std::cout << "CoalPlant: " << grid.find_node("C1")->get_power() << std::endl;
    std::cout << "Battery: " << grid.find_node("B1")->get_power() << std::endl;

    return 0;
}
