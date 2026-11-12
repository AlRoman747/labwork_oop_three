#pragma once
#include <iostream>
enum class Unit
{
    C,
    F,
    K
};

class Temperature
{
private:
    double value_;
    Unit unit_;

public:
    Temperature();
    Temperature(double value, Unit unit);
    Temperature(const Temperature &other);
    Temperature &operator=(Temperature other) noexcept;
    bool operator==(const Temperature &other) const;
    friend std::ostream &operator<<(std::ostream &, const Temperature &);
    bool operator<(const Temperature &other) const;
    Temperature(Temperature &&other) noexcept;
    void canonize(double &value, Unit &unit);
};
