#ifndef BEMTDRIVER_H
#define BEMTDRIVER_H


#include "bemt/driver/bemtConfig.h"
#include "bemt/geometry/bemtGeometryOperator.h"
#include "bemt/geometry/bemtGeometry.h"
#include "bemt/physics/bemtFreestream.h"
#include "bemt/solver/bemtSolver.h"

#include <functional>
#include <utility>

namespace bemt
{

using PolarInterpolator = std::function<std::pair<double, double>(double, double)>;

class Driver
{
public:

    Driver(PolarInterpolator polar_interpolator, Config cfg);
    void initialize();
    void run();
    
    // Getters
    double get_thrust() const {return _solver.get_thrust();}
    double get_torque() const {return _solver.get_torque();}
    double get_power() const {return _solver.get_power();}

    const std::vector<double>& get_dT() const {return _solver.get_dT();}
    const std::vector<double>& get_dC() const {return _solver.get_dC();}

private:

    PolarInterpolator _polar_interpolator;

protected:

    Config _cfg;
    Freestream _freestream;
    GeometryOperator _geom_oper;
    Geometry _geometry;
    Solver _solver;

};

} // namespace bemt

#endif