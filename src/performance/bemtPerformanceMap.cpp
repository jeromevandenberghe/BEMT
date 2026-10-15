#include "bemt/performance/bemtPerformanceMap.h"
#include "bemt/physics/bemtFreestream.h"
#include "bemt/solver/bemtSolver.h"

#include <cmath>
#include <stdexcept>

namespace bemt
{

PerformanceMap::PerformanceMap(const Geometry& geometry,
                               const Polar& polar,
                               const SolverConfig& solver_cfg,
                               const PerformanceMapConfig& map_cfg,
                               double aoa)
    : _geometry(geometry),
      _polar(polar),
      _solver_cfg(solver_cfg),
      _map_cfg(map_cfg),
      _aoa(aoa)
{
}

void PerformanceMap::run()
{
    _vinf.clear();
    _Omega.clear();
    _collective_pitch.clear();
    _altitude.clear();
    _thrust.clear();
    _torque.clear();
    _power.clear();
    _J.clear();
    _CT.clear();
    _CP.clear();
    _efficiency.clear();

    if (_map_cfg.vinf_vect.empty() || _map_cfg.Omega_vect.empty() ||
        _map_cfg.collective_pitch_vect.empty() || _map_cfg.altitude_vect.empty())
        throw std::runtime_error("BEMT PerformanceMap: empty parameter vector");

    const double pi = 3.141592653589793;
    const double D = 2.0 * _geometry.get_radius_tip();

    for (double vinf : _map_cfg.vinf_vect)
    {
        for (double Omega : _map_cfg.Omega_vect)
        {
            for (double pitch : _map_cfg.collective_pitch_vect)
            {
                for (double altitude : _map_cfg.altitude_vect)
                {
                    if (!std::isfinite(vinf) || !std::isfinite(Omega) ||
                        !std::isfinite(pitch) || !std::isfinite(altitude) ||
                        vinf < 0.0 || Omega <= 0.0 || altitude < 0.0 || altitude >= 44330.0)
                        continue;

                    try
                    {
                        Geometry geometry = _geometry;
                        geometry.collective_pitch = pitch;

                        Freestream freestream(_aoa, vinf, altitude, Omega);
                        Solver solver(_polar, freestream, geometry, _solver_cfg.max_iter, _solver_cfg.tol);
                        solver.solve(false);

                        double T = solver.get_thrust();
                        double Q = solver.get_torque();
                        double P = solver.get_power();
                        double rho = freestream.get_density();
                        double n = Omega / (2.0 * pi);

                        if (!std::isfinite(T) || !std::isfinite(Q) || !std::isfinite(P) ||
                            !std::isfinite(rho) || rho <= 0.0 || T <= 0.0 || P <= 0.0)
                            continue;

                        double J = vinf / (n * D);
                        double CT = T / (rho * n * n * D * D * D * D);
                        double CP = P / (rho * n * n * n * D * D * D * D * D);
                        double eta = T * vinf / P;

                        if (!std::isfinite(J) || !std::isfinite(CT) || !std::isfinite(CP) ||
                            !std::isfinite(eta) || eta < 0.0 || eta > 1.0)
                            continue;

                        _vinf.push_back(vinf);
                        _Omega.push_back(Omega);
                        _collective_pitch.push_back(pitch);
                        _altitude.push_back(altitude);
                        _thrust.push_back(T);
                        _torque.push_back(Q);
                        _power.push_back(P);
                        _J.push_back(J);
                        _CT.push_back(CT);
                        _CP.push_back(CP);
                        _efficiency.push_back(eta);
                    }
                    catch (const std::exception&)
                    {
                        continue;
                    }
                }
            }
        }
    }
}

} // namespace bemt
