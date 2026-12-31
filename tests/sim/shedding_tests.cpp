#include "pg/model/Consumer.hpp"
#include "pg/model/Grid.hpp"
#include "pg/sim/Shedding.hpp"

#include <gtest/gtest.h>

// Test cutting priority 3 before 2 before 1...
TEST(SheddingTest, Priority) {
   
    pg::Grid grid;
    pg::Hospital* ho1 = new pg::Hospital("HO1", pg::Power(8.0), 1);
    pg::ResidentialDistrict* h1 = new pg::ResidentialDistrict("H1", pg::Power(40.0), 2);
    pg::Factory* f1 = new pg::Factory("F1", pg::Power(30.0), 3);

    grid.add_node(ho1);
    grid.add_node(h1);
    grid.add_node(f1);

    pg::StepContext step;
    step.day = 0;
    step.hour = 19;
    ho1->start_step(step);
    h1->start_step(step);
    f1->start_step(step);

    pg::PriorityShedding shedding;
    pg::Power cut = shedding.apply(grid, pg::Power(45.0));

    EXPECT_EQ(cut.get_value(), 45.0);
    EXPECT_EQ(f1->get_shed_power().get_value(), 30.0);
    EXPECT_EQ(h1->get_shed_power().get_value(), 15.0);
    EXPECT_EQ(ho1->get_shed_power().get_value(), 0.0);
}

// Test same priority uses file order
TEST(SheddingTest, SamePriority) {
    pg::Grid grid;
    pg::Hospital* c2 = new pg::Hospital("C2", pg::Power(18.0), 2);
    pg::Hospital* c1 = new pg::Hospital("C1", pg::Power(22.0), 2);
    c2->set_file_order(2);
    c1->set_file_order(1);

    grid.add_node(c2);
    grid.add_node(c1);

    pg::StepContext step;
    c2->start_step(step);
    c1->start_step(step);

    pg::PriorityShedding shedding;
    pg::Power cut = shedding.apply(grid, pg::Power(14.0));

    EXPECT_EQ(cut.get_value(), 14.0);
    EXPECT_EQ(c1->get_shed_power().get_value(), 14.0);
    EXPECT_EQ(c2->get_shed_power().get_value(), 0.0);
}

// Test zero or negative deficit cuts nothing
TEST(SheddingTest, NoDeficit) {
    pg::Grid grid;
    pg::Hospital* ho1 = new pg::Hospital("HO1", pg::Power(12.0), 1);
    grid.add_node(ho1);

    pg::StepContext step;
    ho1->start_step(step);

    pg::PriorityShedding shedding;
    EXPECT_EQ(shedding.apply(grid, pg::Power(0.0)).get_value(), 0.0);
    EXPECT_EQ(shedding.apply(grid, pg::Power(-3.0)).get_value(), 0.0);
    EXPECT_EQ(ho1->get_shed_power().get_value(), 0.0);
}

// Test deficit bigger than total demand
TEST(SheddingTest, ExceedsDemand) {
    pg::Grid grid;
    pg::Hospital* ho1 = new pg::Hospital("HO1", pg::Power(8.0), 1);
    pg::Factory* f1 = new pg::Factory("F1", pg::Power(25.0), 3);
    grid.add_node(ho1);
    grid.add_node(f1);

    pg::StepContext step;
    step.day = 0;
    step.hour = 10;
    ho1->start_step(step);
    f1->start_step(step);

    pg::PriorityShedding shedding;
    pg::Power cut = shedding.apply(grid, pg::Power(60.0));

    EXPECT_EQ(cut.get_value(), 33.0);
    EXPECT_EQ(f1->get_shed_power().get_value(), 25.0);
    EXPECT_EQ(ho1->get_shed_power().get_value(), 8.0);
}
