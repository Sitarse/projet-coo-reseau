#include "pg/io/NodeFactory.hpp"

#include "pg/model/Consumer.hpp"
#include "pg/model/Junction.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/model/Storage.hpp"
#include "pg/model/ThermalPlants.hpp"

#include <stdexcept>

namespace pg {

// Helper creation functions for each built-in equipment type.

static Node* create_junction(const std::string& name, const ParamMap& params) {
    if (!params.is_empty()) {
        throw std::runtime_error("Junction does not take parameters");
    }
    return new Junction(name);
}

static Node* create_solar(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 1) {
        throw std::runtime_error("Solar expects only 'pmax'");
    }
    double pmax = params.get_number("pmax");
    return new SolarPlant(name, Power(pmax));
}

static Node* create_wind(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 1) {
        throw std::runtime_error("Wind expects only 'pmax'");
    }
    double pmax = params.get_number("pmax");
    return new WindTurbine(name, Power(pmax));
}

static Node* create_gas(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 5) {
        throw std::runtime_error("Gas expects 5 parameters (pmax, rampe, cout, co2, initial)");
    }
    double pmax = params.get_number("pmax");
    double rampe = params.get_number("rampe");
    double cout = params.get_number("cout");
    double co2 = params.get_number("co2");
    double initial = params.get_number("initial");
    return new GasPlant(name, Power(pmax), rampe, cout, co2, Power(initial));
}

static Node* create_coal(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 5) {
        throw std::runtime_error("Coal expects 5 parameters (pmax, rampe, cout, co2, initial)");
    }
    double pmax = params.get_number("pmax");
    double rampe = params.get_number("rampe");
    double cout = params.get_number("cout");
    double co2 = params.get_number("co2");
    double initial = params.get_number("initial");
    return new CoalPlant(name, Power(pmax), rampe, cout, co2, Power(initial));
}

static Node* create_battery(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 4) {
        throw std::runtime_error("Battery expects 4 parameters (pmax, capacite, rendement, soc)");
    }
    double pmax = params.get_number("pmax");
    double capacite = params.get_number("capacite");
    double rendement = params.get_number("rendement");
    double soc = params.get_number("soc");
    return new Battery(name, Power(pmax), Energy(capacite), rendement, Energy(soc));
}

static Node* create_house(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 2) {
        throw std::runtime_error("House expects 2 parameters (base, priorite)");
    }
    double base = params.get_number("base");
    int priorite = params.get_int("priorite");
    return new ResidentialDistrict(name, Power(base), priorite);
}

static Node* create_factory(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 2) {
        throw std::runtime_error("Factory expects 2 parameters (base, priorite)");
    }
    double base = params.get_number("base");
    int priorite = params.get_int("priorite");
    return new Factory(name, Power(base), priorite);
}

static Node* create_hospital(const std::string& name, const ParamMap& params) {
    if (params.get_size() != 2) {
        throw std::runtime_error("Hospital expects 2 parameters (base, priorite)");
    }
    double base = params.get_number("base");
    int priorite = params.get_int("priorite");
    return new Hospital(name, Power(base), priorite);
}

// NodeFactory methods

void NodeFactory::register_type(const std::string& type, CreatorFunction creator) {
    if (type.empty()) {
        throw std::runtime_error("Node type cannot be empty");
    }
    if (creator == nullptr) {
        throw std::runtime_error("Creator function cannot be null for type '" + type + "'");
    }
    if (has_type(type)) {
        throw std::runtime_error("Node type already registered: '" + type + "'");
    }

    CreatorEntry entry;
    entry.type = type;
    entry.create = creator;
    creators.add(entry);
}

bool NodeFactory::has_type(const std::string& type) const {
    for (std::size_t i = 0; i < creators.get_size(); ++i) {
        if (creators[i].type == type) {
            return true;
        }
    }
    return false;
}

Node* NodeFactory::create(const std::string& type, const std::string& name,
                          const ParamMap& params) const {
    for (std::size_t i = 0; i < creators.get_size(); ++i) {
        if (creators[i].type == type) {
            return creators[i].create(name, params);
        }
    }
    throw std::runtime_error("Unknown node type: '" + type + "'");
}

NodeFactory NodeFactory::create_default() {
    NodeFactory factory;
    factory.register_type("junction", create_junction);
    factory.register_type("solar", create_solar);
    factory.register_type("wind", create_wind);
    factory.register_type("gas", create_gas);
    factory.register_type("coal", create_coal);
    factory.register_type("battery", create_battery);
    factory.register_type("house", create_house);
    factory.register_type("factory", create_factory);
    factory.register_type("hospital", create_hospital);
    return factory;
}

}
