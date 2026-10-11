#pragma once

#include <functional>
#include <utility>

namespace bemt
{

using PolarInterpolator =
    std::function<std::pair<double, double>(double, double)>;

class Driver
{
public:

    Driver(PolarInterpolator polar_interpolator);

    void run();

private:

    PolarInterpolator _polar_interpolator;

};

}