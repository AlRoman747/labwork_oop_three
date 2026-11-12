#include <iostream>
#include "temperature.h"
#include "temperature_set.h"

int main()
{
    TemperatureSet a;
    a += Temperature(0, Unit::C);
    a += Temperature(50, Unit::F);
    a += Temperature(300, Unit::K);

    TemperatureSet b;
    b += Temperature(273.15, Unit::K); // то же, что 0 C
    b += Temperature(100, Unit::C);

    std::cout << "A     = " << a << "\n";
    std::cout << "B     = " << b << "\n";
    std::cout << "A | B = " << (a | b) << "\n";
    std::cout << "A & B = " << (a & b) << "\n";
    std::cout << "A - B = " << (a - b) << "\n";
    return 0;
}
