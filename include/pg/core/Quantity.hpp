#pragma once

#include <ostream>
#include <string>

namespace pg {

/** @brief The units. With them we cannot mix MW and MWh. */
enum class Unit {
    Power,    ///< MW
    Energy,   ///< MWh
    Duration, ///< h
    Cost,     ///< EUR
    Emission  ///< tCO2
};

/**
 * @brief A number with a unit. We cannot add a Power and an Energy: it does not compile.
 *
 * @tparam U The unit, like Unit::Power.
 */
template <Unit U>
class Quantity {

private:
    double value = 0.0; ///< The number.

public:
    /**
     * @brief Makes a quantity equal to 0.
     *
     * @post get_value() == 0.
     */
    Quantity() = default;

    /**
     * @brief Makes a quantity.
     *
     * @param value The number.
     * @post get_value() == value.
     */
    explicit Quantity(double value);

    /**
     * @brief Changes the sign (5 gives -5).
     *
     * @return The new quantity.
     */
    Quantity operator-() const;

    /**
     * @brief Adds two quantities.
     *
     * @param qt Quantity to add.
     * @return The result.
     */
    Quantity operator+(const Quantity& qt) const;

    /**
     * @brief Takes one quantity away from another.
     *
     * @param qt Quantity to take away.
     * @return The result.
     */
    Quantity operator-(const Quantity& qt) const;

    /**
     * @brief Multiplies by a number.
     *
     * @param factor The number.
     * @return The result.
     */
    Quantity operator*(double factor) const;

    /**
     * @brief Divides by a number.
     *
     * @param divisor The number.
     * @return The result.
     * @throws std::invalid_argument If divisor is 0.
     */
    Quantity operator/(double divisor) const;

    /**
     * @brief Divides two quantities with the same unit, like flow / capacity.
     *
     * @param qt The other quantity.
     * @return A number with no unit.
     * @throws std::invalid_argument If qt is 0.
     */
    double operator/(const Quantity& qt) const;

    /**
     * @brief Adds qt to this quantity.
     *
     * @param qt Quantity to add.
     * @return This quantity.
     */
    Quantity& operator+=(const Quantity& qt);

    /**
     * @brief Takes qt away from this quantity.
     *
     * @param qt Quantity to take away.
     * @return This quantity.
     */
    Quantity& operator-=(const Quantity& qt);

    /**
     * @brief Multiplies this quantity by a number.
     *
     * @param factor The number.
     * @return This quantity.
     */
    Quantity& operator*=(double factor);

    /**
     * @brief Divides this quantity by a number.
     *
     * @param divisor The number.
     * @return This quantity.
     * @throws std::invalid_argument If divisor is 0. The value does not change.
     */
    Quantity& operator/=(double divisor);

    /**
     * @brief Are the two numbers exactly the same?
     *
     * @param qt The other quantity.
     * @return True if yes.
     */
    bool operator==(const Quantity& qt) const;

    /**
     * @brief Are the two numbers different?
     *
     * @param qt The other quantity.
     * @return True if yes.
     */
    bool operator!=(const Quantity& qt) const;

    /**
     * @brief Is this one smaller than qt?
     *
     * @param qt The other quantity.
     * @return True if yes.
     */
    bool operator<(const Quantity& qt) const;

    /**
     * @brief Is this one smaller than qt, or equal?
     *
     * @param qt The other quantity.
     * @return True if yes.
     */
    bool operator<=(const Quantity& qt) const;

    /**
     * @brief Is this one bigger than qt?
     *
     * @param qt The other quantity.
     * @return True if yes.
     */
    bool operator>(const Quantity& qt) const;

    /**
     * @brief Is this one bigger than qt, or equal?
     *
     * @param qt The other quantity.
     * @return True if yes.
     */
    bool operator>=(const Quantity& qt) const;

    /**
     * @brief Gets the number without the unit.
     *
     * @return The number.
     */
    double get_value() const;

    /**
     * @brief Gets the unit as text.
     *
     * @return Text like "MW".
     */
    std::string get_unit() const;
};

// --- Short names and other operators ---

using Power = Quantity<Unit::Power>;       ///< Power in MW.
using Energy = Quantity<Unit::Energy>;     ///< Energy in MWh.
using Duration = Quantity<Unit::Duration>; ///< Time in hours.
using Cost = Quantity<Unit::Cost>;         ///< Money in EUR.
using Emission = Quantity<Unit::Emission>; ///< CO2 in tonnes.

/**
 * @brief Same as qt * factor, but with the number first.
 *
 * @tparam U The unit.
 * @param factor The number.
 * @param qt The quantity.
 * @return The result.
 */
template <Unit U>
Quantity<U> operator*(double factor, const Quantity<U>& qt);

/**
 * @brief Prints the number and the unit, like "50 MW".
 *
 * @tparam U The unit.
 * @param os Where to print.
 * @param qt What to print.
 * @return The stream.
 */
template <Unit U>
std::ostream& operator<<(std::ostream& os, const Quantity<U>& qt);

/**
 * @brief Power times time gives energy (MW * h = MWh).
 *
 * @param p The power.
 * @param dt The time.
 * @return The energy.
 */
Energy operator*(Power p, Duration dt);

/**
 * @brief Same, but with the time first.
 *
 * @param dt The time.
 * @param p The power.
 * @return The energy.
 */
Energy operator*(Duration dt, Power p);

/**
 * @brief Energy divided by time gives power.
 *
 * @param e The energy.
 * @param dt The time.
 * @return The power.
 * @throws std::invalid_argument If dt is 0.
 */
Power operator/(Energy e, Duration dt);

}

#include "Quantity.inc"
