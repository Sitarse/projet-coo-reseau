#pragma once

#include "pg/model/Producer.hpp"

namespace pg {

    /** @brief A gas plant ("gas"). */
    class GasPlant : public DispatchableProducer {
        public:
            /** @copydoc DispatchableProducer::DispatchableProducer */
            GasPlant(std::string name, Power max_power, double ramp,
                    double cost, double co2, Power initial_power);

            std::string get_type() const override;
    };

    /** @brief A coal plant ("coal"). */
    class CoalPlant : public DispatchableProducer {
        public:
            /** @copydoc DispatchableProducer::DispatchableProducer */
            CoalPlant(std::string name, Power max_power, double ramp,
                    double cost, double co2, Power initial_power);

            std::string get_type() const override;
    };

}