#ifndef BEMTDRIVER_H
#define BEMTDRIVER_H


#include "bemt/driver/bemtConfig.h"
#include "bemt/geometry/bemtGeometryOperator.h"
#include "bemt/geometry/bemtGeometry.h"
#include "bemt/physics/bemtFreestream.h"
#include "bemt/solver/bemtSolver.h"
#include "bemt/physics/bemtPolar.h"
#include "bemt/performance/bemtPerformanceMap.h"
#include "bemt/wake/bemtConwayJohnsonWake.h"
#include "bemt/wake/bemtConwayBemtWake.h"

namespace bemt
{


class Driver
{
public:

    Driver(Config cfg);
    void initialize();
    void run();
    void run_performance_map();
    Wake compute_wake(const std::vector<double>& coordinates) const;
    
    // Getters
    double get_thrust() const {return _solver.get_thrust();}
    double get_torque() const {return _solver.get_torque();}
    double get_power() const {return _solver.get_power();}

    const std::vector<double>& get_cl() const {return _solver.get_cl();}
    const std::vector<double>& get_cd() const {return _solver.get_cd();}
    const std::vector<double>& get_alpha() const {return _solver.get_alpha();}
    const std::vector<double>& get_Re() const {return _solver.get_Re();}

    const std::vector<double>& get_dT() const {return _solver.get_dT();}
    const std::vector<double>& get_dC() const {return _solver.get_dC();}

    const std::vector<double>& get_map_vinf() const {return _performance_map.get_vinf();}
    const std::vector<double>& get_map_Omega() const {return _performance_map.get_Omega();}
    const std::vector<double>& get_map_collective_pitch() const {return _performance_map.get_collective_pitch();}
    const std::vector<double>& get_map_altitude() const {return _performance_map.get_altitude();}
    const std::vector<double>& get_map_thrust() const {return _performance_map.get_thrust();}
    const std::vector<double>& get_map_torque() const {return _performance_map.get_torque();}
    const std::vector<double>& get_map_power() const {return _performance_map.get_power();}
    const std::vector<double>& get_map_J() const {return _performance_map.get_J();}
    const std::vector<double>& get_map_CT() const {return _performance_map.get_CT();}
    const std::vector<double>& get_map_CP() const {return _performance_map.get_CP();}
    const std::vector<double>& get_map_efficiency() const {return _performance_map.get_efficiency();}

    const std::vector<double>& get_va3() const {return _solver.get_va3();}


protected:

    Config _cfg;
    Freestream _freestream;
    GeometryOperator _geom_oper;
    Geometry _geometry;
    Polar _polar;
    Solver _solver;
    PerformanceMap _performance_map;

};

} // namespace bemt

#endif