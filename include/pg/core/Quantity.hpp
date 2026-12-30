#pragma once

#include <ostream>
#include <string>

namespace pg {

/// Units supported by Quantity so different physical units cannot be mixed.
enum class Unit {
    Power,
    Energy,
    Duration,
    Cost,
    Emission
};

/// Value with a physical unit checked at compile time.
template <Unit U>
class Quantity {

private:
    double value = 0.0;

public:
    /// Creates a quantity initialized to 0.
    Quantity() = default;

    /// Creates a quantity from a numeric value.
    explicit Quantity(double value);

    /// Returns the opposite value.
    Quantity operator-() const;

    /// Adds two quantities of the same unit.
    Quantity operator+(const Quantity& qt) const;

    /// Subtracts two quantities of the same unit.
    Quantity operator-(const Quantity& qt) const;

    /// Multiplies this quantity by a number.
    Quantity operator*(double factor) const;

    /// Divides this quantity by a number (throws if divisor is 0).
    Quantity operator/(double divisor) const;

    /// Returns the ratio between two quantities of the same unit (throws if qt is 0).
    double operator/(const Quantity& qt) const;

    /// Adds another quantity to this one.
    Quantity& operator+=(const Quantity& qt);

    /// Subtracts another quantity from this one.
    Quantity& operator-=(const Quantity& qt);

    /// Multiplies this quantity in place by a number.
    Quantity& operator*=(double factor);

    /// Divides this quantity in place by a number (throws if divisor is 0).
    Quantity& operator/=(double divisor);

    bool operator==(const Quantity& qt) const;
    bool operator!=(const Quantity& qt) const;
    bool operator<(const Quantity& qt) const;
    bool operator<=(const Quantity& qt) const;
    bool operator>(const Quantity& qt) const;
    bool operator>=(const Quantity& qt) const;

    /// Returns the raw numeric value.
    double get_value() const;

    /// Returns the unit symbol (e.g. "MW", "MWh", "h").
    std::string get_unit() const;
};

// --- Type aliases and external operators ---

using Power = Quantity<Unit::Power>;       ///< Power in MW.
using Energy = Quantity<Unit::Energy>;     ///< Energy in MWh.
using Duration = Quantity<Unit::Duration>; ///< Duration in hours.
using Cost = Quantity<Unit::Cost>;         ///< Cost in EUR.
using Emission = Quantity<Unit::Emission>; ///< CO2 emissions in tCO2.

/// Multiplies a number on the left by a quantity.
template <Unit U>
Quantity<U> operator*(double factor, const Quantity<U>& qt);

/// Prints the value followed by its unit (e.g. "50 MW").
template <Unit U>
std::ostream& operator<<(std::ostream& os, const Quantity<U>& qt);

/// Converts power over a duration into energy (MW * h -> MWh).
Energy operator*(Power p, Duration dt);

/// Converts a duration and power into energy (h * MW -> MWh).
Energy operator*(Duration dt, Power p);

/// Converts energy over a duration into power (MWh / h -> MW, throws if dt is 0).
Power operator/(Energy e, Duration dt);

}

#include "Quantity.inc"
