#include "pg/io/NodeFactory.hpp"

#include "pg/model/Consumer.hpp"
#include "pg/model/Junction.hpp"
#include "pg/model/RenewablePlants.hpp"
#include "pg/model/Storage.hpp"
#include "pg/model/ThermalPlants.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

static pg::Node* create_custom_junction(const std::string& name, const pg::ParamMap&) {
    return new pg::Junction(name);
}

// Test creating all built-in equipment types with valid parameters
TEST(NodeFactoryTest, CreateAllBuiltInTypes) {
    pg::NodeFactory factory = pg::NodeFactory::create_default();

    pg::ParamMap empty;
    pg::Node* j0 = factory.create("junction", "J0", empty);
    EXPECT_EQ(j0->get_name(), "J0");
    EXPECT_EQ(j0->get_type(), "junction");
    delete j0;

    pg::ParamMap solar_params;
    solar_params.set("pmax", "50");
    pg::Node* s1 = factory.create("solar", "S1", solar_params);
    EXPECT_EQ(s1->get_type(), "solar");
    delete s1;

    pg::ParamMap wind_params;
    wind_params.set("pmax", "40");
    pg::Node* w1 = factory.create("wind", "W1", wind_params);
    EXPECT_EQ(w1->get_type(), "wind");
    delete w1;

    pg::ParamMap gas_params;
    gas_params.set("pmax", "60");
    gas_params.set("rampe", "20");
    gas_params.set("cout", "90");
    gas_params.set("co2", "0.4");
    gas_params.set("initial", "0");
    pg::Node* g1 = factory.create("gas", "G1", gas_params);
    EXPECT_EQ(g1->get_type(), "gas");
    delete g1;

    pg::ParamMap coal_params;
    coal_params.set("pmax", "30");
    coal_params.set("rampe", "5");
    coal_params.set("cout", "40");
    coal_params.set("co2", "0.95");
    coal_params.set("initial", "0");
    pg::Node* c1 = factory.create("coal", "C1", coal_params);
    EXPECT_EQ(c1->get_type(), "coal");
    delete c1;

    pg::ParamMap bat_params;
    bat_params.set("pmax", "25");
    bat_params.set("capacite", "100");
    bat_params.set("rendement", "0.9");
    bat_params.set("soc", "50");
    pg::Node* b1 = factory.create("battery", "B1", bat_params);
    EXPECT_EQ(b1->get_type(), "battery");
    delete b1;

    pg::ParamMap house_params;
    house_params.set("base", "40");
    house_params.set("priorite", "2");
    pg::Node* h1 = factory.create("house", "H1", house_params);
    EXPECT_EQ(h1->get_type(), "house");
    delete h1;

    pg::ParamMap factory_params;
    factory_params.set("base", "30");
    factory_params.set("priorite", "3");
    pg::Node* f1 = factory.create("factory", "F1", factory_params);
    EXPECT_EQ(f1->get_type(), "factory");
    delete f1;

    pg::ParamMap hosp_params;
    hosp_params.set("base", "8");
    hosp_params.set("priorite", "1");
    pg::Node* ho1 = factory.create("hospital", "HO1", hosp_params);
    EXPECT_EQ(ho1->get_type(), "hospital");
    delete ho1;
}

// Test registering a new custom type without changing existing classes
TEST(NodeFactoryTest, RegisterCustomType) {
    pg::NodeFactory factory;
    factory.register_type("custom_node", create_custom_junction);

    EXPECT_TRUE(factory.has_type("custom_node"));
    pg::ParamMap empty;
    pg::Node* node = factory.create("custom_node", "X1", empty);
    EXPECT_EQ(node->get_name(), "X1");
    delete node;

    // Registering the same type twice must fail
    EXPECT_THROW(factory.register_type("custom_node", create_custom_junction), std::runtime_error);
}

// Test error handling for unknown type and missing/invalid parameters
TEST(NodeFactoryTest, Errors) {
    pg::NodeFactory factory = pg::NodeFactory::create_default();
    pg::ParamMap empty;

    EXPECT_THROW(factory.create("nuclear", "N1", empty), std::runtime_error);
    EXPECT_THROW(factory.create("solar", "S1", empty), std::runtime_error);

    pg::ParamMap bad_solar;
    bad_solar.set("pmax", "50");
    bad_solar.set("extra", "10");
    EXPECT_THROW(factory.create("solar", "S1", bad_solar), std::runtime_error);

    pg::ParamMap neg_solar;
    neg_solar.set("pmax", "-10");
    EXPECT_THROW(factory.create("solar", "S1", neg_solar), std::invalid_argument);
}
