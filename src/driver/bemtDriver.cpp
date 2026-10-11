#include "bemt/driver/bemtDriver.h"

#include <iostream>
#include <utility>

namespace bemt
{

Driver::Driver(PolarInterpolator polar_interpolator)
    : _polar_interpolator(std::move(polar_interpolator))
{
}

void Driver::run()
{
    double Re = 1.0e6;
    double alpha = 5.0;

    auto [cl, cd] = _polar_interpolator(Re, alpha);

    std::cout << "Re = " << Re << std::endl;
    std::cout << "Alpha = " << alpha << std::endl;
    std::cout << "Cl = " << cl << std::endl;
    std::cout << "Cd = " << cd << std::endl;
}

}