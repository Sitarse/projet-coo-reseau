#pragma once

#include "pg/model/Grid.hpp"
#include "pg/model/StepContext.hpp"

#include <string>

namespace pg {

    /** @brief Rule that decides how to use thermal plants and batteries at each step. */
    class Strategy {
        public:
            /** @brief Virtual destructor. */
            virtual ~Strategy() = default;

            /**
             * @brief Gets the name of the strategy.
             *
             * @return Text like "Economic", "Low carbon" or "Smoothing".
             */
            virtual std::string get_name() const = 0;

            /**
             * @brief Sets the power of thermal plants and batteries for one step.
             *
             * @param grid The grid to control.
             * @param step Time and weather of the step.
             */
            virtual void dispatch(Grid& grid, const StepContext& step) const = 0;
    };

    /** @brief S1: uses cheapest thermal plants first (coal before gas). */
    class EconomicStrategy : public Strategy {
        private:
            double reserve; ///< Fraction of battery energy kept for emergencies.

        public:
            /**
             * @brief Makes the economic strategy.
             *
             * @param reserve Battery reserve ratio, 0.2 by default.
             */
            explicit EconomicStrategy(double reserve = 0.2);

            std::string get_name() const override;
            void dispatch(Grid& grid, const StepContext& step) const override;
    };

    /** @brief S2: uses cleanest thermal plants first (gas before coal) and keeps a 20% battery reserve. */
    class LowCarbonStrategy : public Strategy {
        private:
            double reserve; ///< Fraction of battery energy kept for emergencies.

        public:
            /**
             * @brief Makes the low carbon strategy.
             *
             * @param reserve Battery reserve ratio, 0.2 by default.
             */
            explicit LowCarbonStrategy(double reserve = 0.2);

            std::string get_name() const override;
            void dispatch(Grid& grid, const StepContext& step) const override;
    };

    /** @brief S3: uses batteries to keep thermal plants stable. */
    class SmoothStrategy : public Strategy {
        private:
            double reserve; ///< Fraction of battery energy kept for emergencies.

        public:
            /**
             * @brief Makes the smoothing strategy.
             *
             * @param reserve Battery reserve ratio, 0.2 by default.
             */
            explicit SmoothStrategy(double reserve = 0.2);

            std::string get_name() const override;
            void dispatch(Grid& grid, const StepContext& step) const override;
    };
}
