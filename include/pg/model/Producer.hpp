#pragma once

#include "pg/model/Node.hpp"

namespace pg {

    class Producer : public Node {
    protected:
        Power max_power;
        Power power;

    public:
        Producer(std::string name, Power max_power);

        Power get_max_power() const;
        Power get_power() const override;

        virtual bool is_renewable() const = 0;
        virtual Cost get_cost(Duration dt) const;
        virtual Emission get_emissions(Duration dt) const;
    };

    class RenewableProducer : public Producer {
    protected:
        Power available;
        virtual Power calculate_power(const StepContext& step) const = 0;

    public:
        RenewableProducer(std::string name, Power max_power);

        Power get_available() const;
        Power get_wasted() const;
        void set_power(Power target);

        bool is_renewable() const override;
        NodeRole get_role() const override;
        
        std::string get_details() const override;
        
        void start_step(const StepContext& step) override;
        void end_step(Duration dt) override;

        void reset() override;
        
    };

}