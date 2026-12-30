#pragma once

#include "pg/model/Producer.hpp"

namespace pg {

    class SolarPlant : public RenewableProducer {
        protected:
            Power calculate_power(const StepContext& step) const override;

        public:
            SolarPlant(std::string name, Power max_power);
            std::string get_type() const override;
    };

    class WindTurbine : public RenewableProducer {
        protected:
            Power calculate_power(const StepContext& step) const override;

        public:
            WindTurbine(std::string name, Power max_power);
            std::string get_type() const override;
    };

}
