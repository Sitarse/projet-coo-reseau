#pragma once

#include "pg/model/Producer.hpp"

namespace pg {

    /**
     * @brief Solar panels ("solar"). They work from 6h to 18h, with the most power at 12h. More
     *        clouds, less power.
     */
    class SolarPlant : public RenewableProducer {
        protected:
            Power calculate_power(const StepContext& step) const override;

        public:
            /** @copydoc RenewableProducer::RenewableProducer */
            SolarPlant(std::string name, Power max_power);

            std::string get_type() const override;
    };

    /**
     * @brief Wind turbine ("wind"). No power under 3 m/s or over 25 m/s. Max power from 12 m/s.
     *        Between 3 and 12, it grows like a cube.
     */
    class WindTurbine : public RenewableProducer {
        protected:
            Power calculate_power(const StepContext& step) const override;

        public:
            /** @copydoc RenewableProducer::RenewableProducer */
            WindTurbine(std::string name, Power max_power);

            std::string get_type() const override;
    };

}
