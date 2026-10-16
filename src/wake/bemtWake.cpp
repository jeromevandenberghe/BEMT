#include "bemt/wake/bemtWake.h"

#include <stdexcept>

namespace bemt
{

Wake::Wake(const std::vector<double>& coordinates)
    : _coordinates(coordinates)
{
    if (_coordinates.size() % 3 != 0)
        throw std::invalid_argument("BEMT Wake: coordinates must contain x,y,z triples");
}

void Wake::set_velocities(
    const std::vector<double>& va,
    const std::vector<double>& vr,
    const std::vector<double>& vu)
{
    std::size_t npoints = _coordinates.size() / 3;
    if (va.size() != npoints || vr.size() != npoints || vu.size() != npoints)
        throw std::invalid_argument("BEMT Wake: invalid velocity array sizes");

    _va_wake = va;
    _vr_wake = vr;
    _vu_wake = vu;
}

} // namespace bemt
