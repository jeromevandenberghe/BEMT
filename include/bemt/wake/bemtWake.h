#ifndef BEMTWAKE_H
#define BEMTWAKE_H

#include <vector>

namespace bemt
{

class Wake
{
private:

    std::vector<double> _coordinates;
    std::vector<double> _va_wake;
    std::vector<double> _vr_wake;
    std::vector<double> _vu_wake;

public:

    explicit Wake(const std::vector<double>& coordinates);

    void set_velocities(
        const std::vector<double>& va,
        const std::vector<double>& vr,
        const std::vector<double>& vu);

    const std::vector<double>& get_coordinates() const {return _coordinates;}
    const std::vector<double>& get_axial_velocity() const {return _va_wake;}
    const std::vector<double>& get_radial_velocity() const {return _vr_wake;}
    const std::vector<double>& get_tangential_velocity() const {return _vu_wake;}
};

} // namespace bemt

#endif
