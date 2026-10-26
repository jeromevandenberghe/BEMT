#ifndef BEMTSOLVER_H
#define BEMTSOLVER_H

#include "bemt/geometry/bemtGeometry.h"
#include "bemt/physics/bemtFreestream.h"
#include "bemt/physics/bemtPolar.h"

#include <cstddef>
#include <vector>

namespace bemt
{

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
    std::vector<double> cl_section;
    std::vector<double> cd_section;

    double _thrust;
    double _torque;
    double _power;

public:

    Solver(const Polar& polar,
       const Freestream& freestream,
       const Geometry& geometry,
       std::size_t max_iter,
       double tol);

    void solve(bool verbose = true);

    void post();

    double get_thrust() const {return _thrust;}
    double get_torque() const {return _torque;}
    double get_power() const {return _power;}
    const std::vector<double>& get_dT() const {return dT;}
    const std::vector<double>& get_dC() const {return dC;}
    const std::vector<double>& get_cl_section() const {return cl_section;}
    const std::vector<double>& get_cd_section() const {return cd_section;}
    const std::vector<double>& get_vu2plus() const {return vu2plus;}
    const std::vector<double>& get_va3() const {return va3;}
    const std::vector<double>& get_cl() const {return cl_section;}
    const std::vector<double>& get_cd() const {return cd_section;}
    const std::vector<double>& get_alpha() const {return aoa_section;}
    const std::vector<double>& get_Re() const {return Re_section;}

private:

    const Polar& _polar;

};

} // namespace bemt

#endif