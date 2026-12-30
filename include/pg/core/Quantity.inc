#pragma once

#include "Quantity.hpp"

#include <stdexcept>

namespace pg {

template <Unit U>
Quantity<U>::Quantity(double value) {
    this->value = value;
}

template <Unit U>
Quantity<U> Quantity<U>::operator-() const {
    return Quantity(-value);
}

template <Unit U>
Quantity<U> Quantity<U>::operator+(const Quantity& qt) const {
    return Quantity(value + qt.value);
}

template <Unit U>
Quantity<U> Quantity<U>::operator-(const Quantity& qt) const {
    return Quantity(value - qt.value);
}

template <Unit U>
Quantity<U> Quantity<U>::operator*(double factor) const {
    return Quantity(value * factor);
}

template <Unit U>
Quantity<U> Quantity<U>::operator/(double divisor) const {
    if (divisor == 0.0) {
        throw std::invalid_argument("Quantity: division by zero");
    }
    return Quantity(value / divisor);
}

template <Unit U>
double Quantity<U>::operator/(const Quantity& qt) const {
    if (qt.value == 0.0) {
        throw std::invalid_argument("Quantity: division by zero");
    }
    return value / qt.value;
}

template <Unit U>
Quantity<U>& Quantity<U>::operator+=(const Quantity& qt) {
    value += qt.value;
    return *this;
}

template <Unit U>
Quantity<U>& Quantity<U>::operator-=(const Quantity& qt) {
    value -= qt.value;
    return *this;
}

template <Unit U>
Quantity<U>& Quantity<U>::operator*=(double factor) {
    value *= factor;
    return *this;
}

template <Unit U>
Quantity<U>& Quantity<U>::operator/=(double divisor) {
    if (divisor == 0.0) {
        throw std::invalid_argument("Quantity: division by zero");
    }
    value /= divisor;
    return *this;
}

template <Unit U>
bool Quantity<U>::operator==(const Quantity& qt) const {
    return value == qt.value;
}

template <Unit U>
bool Quantity<U>::operator!=(const Quantity& qt) const {
    return value != qt.value;
}

template <Unit U>
bool Quantity<U>::operator<(const Quantity& qt) const {
    return value < qt.value;
}

template <Unit U>
bool Quantity<U>::operator<=(const Quantity& qt) const {
    return value <= qt.value;
}

template <Unit U>
bool Quantity<U>::operator>(const Quantity& qt) const {
    return value > qt.value;
}

template <Unit U>
bool Quantity<U>::operator>=(const Quantity& qt) const {
    return value >= qt.value;
}

template <Unit U>
double Quantity<U>::get_value() const {
    return value;
}

template <Unit U>
std::string Quantity<U>::get_unit() const {
    switch (U) {
    case Unit::Power:
        return "MW";
    case Unit::Energy:
        return "MWh";
    case Unit::Duration:
        return "h";
    case Unit::Cost:
        return "EUR";
    case Unit::Emission:
        return "tCO2";
    }
    return "";
}

template <Unit U>
Quantity<U> operator*(double factor, const Quantity<U>& qt) {
    return qt * factor;
}

template <Unit U>
std::ostream& operator<<(std::ostream& os, const Quantity<U>& qt) {
    return os << qt.get_value() << ' ' << qt.get_unit();
}

inline Energy operator*(Power p, Duration dt) {
    return Energy(p.get_value() * dt.get_value());
}

inline Energy operator*(Duration dt, Power p) {
    return Energy(dt.get_value() * p.get_value());
}

inline Power operator/(Energy e, Duration dt) {
    if (dt.get_value() == 0.0) {
        throw std::invalid_argument("Energy / Duration: division by zero");
    }
    return Power(e.get_value() / dt.get_value());
}

}