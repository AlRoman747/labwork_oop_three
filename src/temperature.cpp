#include <iostream>
#include <stdexcept>
#include <cmath>
#include <utility>
#include "temperature.h"

void Temperature::canonize(double &value, Unit &unit)
{
    if (unit == Unit::C && value < -273.15)
    {
        throw std::invalid_argument("Temperature in Celsius cannot be below -273");
    }
    if (unit == Unit::F && value < -459.67)
    {
        throw std::invalid_argument("Temperature in Fahrenheit cannot be below -459");
    }
    if (unit == Unit::K && value < 0)
    {
        throw std::invalid_argument("Temperature in Kelvin cannot be below 0");
    }
    if (unit == Unit::K)
    {
        value -= 273.15;
        unit = Unit::C;
    }
    else if (unit == Unit::F)
    {
        value = (value - 32) * (double)5 / 9;
        unit = Unit::C;
    }
}

Temperature::Temperature(double value, Unit unit)
{
    canonize(value, unit);
    value_ = value;
    unit_ = unit;
}
Temperature::Temperature(const Temperature &other) : value_(other.value_), unit_(other.unit_) {}

Temperature &Temperature::operator=(Temperature other) noexcept
{
    std::swap(value_, other.value_);
    std::swap(unit_, other.unit_);
    return *this;
}

bool Temperature::operator==(const Temperature &other) const
{
    return std::abs(value_ - other.value_) < 1e-9;
}

std::ostream &operator<<(std::ostream &os, const Temperature &temp)
{
    os << temp.value_ << " ";

    switch (temp.unit_)
    {
    case Unit::C:
        os << "C";
        break;
    case Unit::F:
        os << "F";
        break;
    case Unit::K:
        os << "K";
        break;
    }

    return os;
}

bool Temperature::operator<(const Temperature &other) const
{
    return (other.value_ - value_) > 1e-9;
}
Temperature::Temperature(Temperature &&other) noexcept : value_(other.value_), unit_(other.unit_)
{
    other.value_ = 0.0;
    other.unit_ = Unit::C;
}
