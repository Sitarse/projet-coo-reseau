#pragma once

#include "pg/model/Node.hpp"

namespace pg {

    /** @brief Something that makes power (solar, wind, gas or coal). */
    class Producer : public Node {
    protected:
        Power max_power; ///< Max power in MW.
        Power power;     ///< Power we give to the grid now.

    public:
        /**
         * @brief Makes a producer.
         *
         * @param name Name in the file, like G1 or S1.
         * @param max_power Max power (pmax in the file).
         * @throws std::invalid_argument If the name is empty or max_power < 0.
         */
        Producer(std::string name, Power max_power);

        /**
         * @brief Gets the max power.
         *
         * @return Power in MW.
         */
        Power get_max_power() const;

        /**
         * @brief Gets the power we give to the grid now.
         *
         * @return Power in MW.
         */
        Power get_power() const override;

        /**
         * @brief Is it renewable?
         *
         * @return True for solar and wind.
         */
        virtual bool is_renewable() const = 0;

        /**
         * @brief Cost during dt.
         *
         * @param dt Time of one step.
         * @return Cost in EUR. 0 for solar and wind.
         * @pre dt > 0.
         */
        virtual Cost get_cost(Duration dt) const;

        /**
         * @brief CO2 during dt.
         *
         * @param dt Time of one step.
         * @return CO2 in tonnes. 0 for solar and wind.
         * @pre dt > 0.
         */
        virtual Emission get_emissions(Duration dt) const;
    };

    /**
     * @brief A producer that needs the weather. We can only make it produce less.
     *
     * @invariant 0 <= get_power() <= get_available() <= get_max_power().
     */
    class RenewableProducer : public Producer {
        protected:
            Power available; ///< Max power with this weather.

            /**
             * @brief Computes the max power with this weather.
             *
             * @param step Time and weather of the step.
             * @return Power in MW. start_step() keeps it between 0 and get_max_power().
             */
            virtual Power calculate_power(const StepContext& step) const = 0;

        public:
            /**
             * @brief Makes a weather producer.
             *
             * @param name Name in the file.
             * @param max_power Max power (pmax in the file).
             * @throws std::invalid_argument If the name is empty or max_power < 0.
             */
            RenewableProducer(std::string name, Power max_power);

            /**
             * @brief Gets the max power with this weather.
             *
             * @return Power in MW.
             */
            Power get_available() const;

            /**
             * @brief Gets the power we do not use.
             *
             * @return get_available() - get_power().
             */
            Power get_wasted() const;

            /**
             * @brief Changes the power we give.
             *
             * @param target Power we want.
             * @post 0 <= get_power() <= get_available(). If the value is too small or too big, we
             *     fix it.
             */
            void set_power(Power target);

            bool is_renewable() const override;
            NodeRole get_role() const override;
            std::string get_details() const override;

            void start_step(const StepContext& step) override;
            void end_step(Duration dt) override;
            void reset() override;
    };

    /**
     * @brief A plant we control, like gas or coal. It cannot change fast (ramp). It has a cost and
     *        CO2.
     *
     * @invariant 0 <= get_power() <= get_max_power().
     */
    class DispatchableProducer : public Producer {
        protected:
            double ramp;          ///< Max change in one hour, in MW.
            double cost;          ///< Price of 1 MWh, in EUR.
            double co2;           ///< CO2 for 1 MWh, in tonnes.
            Power initial_power;  ///< Power before step 0.
            Power previous_power; ///< Power of the last step.

        public:
            /**
             * @brief Makes a plant.
             *
             * @param name Name in the file.
             * @param max_power Max power (pmax in the file).
             * @param ramp Max change in one hour, in MW (rampe).
             * @param cost Price of 1 MWh, in EUR (cout).
             * @param co2 CO2 for 1 MWh, in tonnes.
             * @param initial_power Power before step 0 (initial).
             * @post get_previous_power() == initial_power and get_power() == 0.
             * @throws std::invalid_argument If the name is empty, a value is < 0 or initial_power >
             *     max_power.
             */
            DispatchableProducer(std::string name, Power max_power, double ramp,
                                 double cost, double co2, Power initial_power);

            /**
             * @brief Gets the max change in one hour.
             *
             * @return Value in MW/h.
             */
            double get_ramp() const;

            /**
             * @brief Gets the price of 1 MWh.
             *
             * @return Price in EUR.
             */
            double get_cost_rate() const;

            /**
             * @brief Gets the CO2 for 1 MWh.
             *
             * @return Tonnes of CO2.
             */
            double get_co2_rate() const;

            /**
             * @brief Gets the power of the last step. The ramp starts from it.
             *
             * @return Power in MW.
             */
            Power get_previous_power() const;

            /**
             * @brief Lowest power we can ask now.
             *
             * @param dt Time of one step.
             * @return get_previous_power() - ramp, but not below 0.
             * @pre dt > 0.
             */
            Power get_min_power(Duration dt) const;

            /**
             * @brief Highest power we can ask now.
             *
             * @param dt Time of one step.
             * @return get_previous_power() + ramp, but not above get_max_power().
             * @pre dt > 0.
             */
            Power get_max_step_power(Duration dt) const;

            /**
             * @brief Asks the plant for a power.
             *
             * @param target Power we want.
             * @param dt Time of one step.
             * @pre dt > 0.
             * @post get_min_power(dt) <= get_power() <= get_max_step_power(dt). If the value is too
             *     small or too big, we fix it.
             */
            void set_power(Power target, Duration dt);

            Cost get_cost(Duration dt) const override;
            Emission get_emissions(Duration dt) const override;

            bool is_renewable() const override;
            NodeRole get_role() const override;
            std::string get_details() const override;

            void start_step(const StepContext& step) override;
            void end_step(Duration dt) override;
            void reset() override;
    };
}
