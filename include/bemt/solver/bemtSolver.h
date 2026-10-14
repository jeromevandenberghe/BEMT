#ifndef BEMTSOLVER_H
#define BEMTSOLVER_H

#include "bemt/geometry/bemtGeometry.h"
#include "bemt/physics/bemtFreestream.h"

#include <cstddef>
#include <vector>
#include <functional>
#include <utility>

namespace bemt
{

using PolarInterpolator = std::function<std::pair<double, double>(double, double)>;

class Solver
{
protected:

    const Freestream& _freestream;
    const Geometry& _geometry;

    std::size_t _max_iter;
    double _tol;

    std::vector<double> va2;
    std::vector<double> vu2;
    std::vector<double> vu2plus;
    std::vector<double> va3;
    std::vector<double> wa2;
    std::vector<double> wu2;
    std::vector<double> w2;
    std::vector<double> beta2;
    std::vector<double> aoa_section;
    std::vector<double> Re_section;
    std::vector<double> dm_dot;
    std::vector<double> dL;
    std::vector<double> dD;
    std::vector<double> dT;
    std::vector<double> dC;

    double _thrust;
    double _torque;
    double _power;

public:

    Solver(PolarInterpolator polar_interpolator,
           const Freestream& freestream,
           const Geometry& geometry,
           std::size_t max_iter,
           double tol);

    void solve();

    void post();

    double get_thrust() const { return _thrust; }
    double get_torque() const { return _torque; }
    double get_power() const { return _power; }
    const std::vector<double>& get_dT() const {return dT;}
    const std::vector<double>& get_dC() const {return dC;}

private:

    PolarInterpolator _polar_interpolator;

};

} // namespace bemt

#endif