#ifndef BEMTPERFORMANCEMAP_H
#define BEMTPERFORMANCEMAP_H

#include "bemt/driver/bemtConfig.h"
#include "bemt/geometry/bemtGeometry.h"
#include "bemt/physics/bemtPolar.h"

#include <vector>

namespace bemt
{

class PerformanceMap
{
private:

    const Geometry& _geometry;
    const Polar& _polar;

    SolverConfig _solver_cfg;
    PerformanceMapConfig _map_cfg;
    double _aoa;

    std::vector<double> _vinf;
    std::vector<double> _Omega;
    std::vector<double> _collective_pitch;
    std::vector<double> _altitude;
    std::vector<double> _thrust;
    std::vector<double> _torque;
    std::vector<double> _power;
    std::vector<double> _J;
    std::vector<double> _CT;
    std::vector<double> _CP;
    std::vector<double> _efficiency;

public:

    PerformanceMap(const Geometry& geometry,
                   const Polar& polar,
                   const SolverConfig& solver_cfg,
                   const PerformanceMapConfig& map_cfg,
                   double aoa);

    void run();

    const std::vector<double>& get_vinf() const {return _vinf;}
    const std::vector<double>& get_Omega() const {return _Omega;}
    const std::vector<double>& get_collective_pitch() const {return _collective_pitch;}
    const std::vector<double>& get_altitude() const {return _altitude;}
    const std::vector<double>& get_thrust() const {return _thrust;}
    const std::vector<double>& get_torque() const {return _torque;}
    const std::vector<double>& get_power() const {return _power;}
    const std::vector<double>& get_J() const {return _J;}
    const std::vector<double>& get_CT() const {return _CT;}
    const std::vector<double>& get_CP() const {return _CP;}
    const std::vector<double>& get_efficiency() const {return _efficiency;}

};

} // namespace bemt

#endif
