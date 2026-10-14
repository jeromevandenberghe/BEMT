#include "bemt/solver/bemtSolver.h"

#include <iostream>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace bemt
{

Solver::Solver(PolarInterpolator polar_interpolator,
               const Freestream& freestream,
               const Geometry& geometry,
               std::size_t max_iter,
               double tol)
    : _freestream(freestream),
      _geometry(geometry),
      _max_iter(max_iter),
      _tol(tol),
      _thrust(0.0),
      _torque(0.0),
      _power(0.0),
      _polar_interpolator(std::move(polar_interpolator))
{
    if (!_polar_interpolator)
        throw std::invalid_argument("BEMT Solver: invalid polar interpolator");

    if (_max_iter == 0 || !(_tol > 0.0) || !std::isfinite(_tol))
        throw std::invalid_argument("BEMT Solver: invalid convergence parameters");
}

void Solver::solve()
{
    std::cout << "BEMT Solver initialized." << std::endl;

    std::cout << "Number of blade elements: "
              << _geometry.get_n_elements()
              << std::endl;

    std::cout << "Maximum iterations: "
              << _max_iter
              << std::endl;

    std::cout << "Tolerance: "
              << _tol
              << std::endl;

    // Geometrical parameters:
    std::size_t n_elements = _geometry.get_n_elements();
    std::size_t n_blades = _geometry.get_n_blades();
    std::vector<double> radius_vect = _geometry.get_radius_vect();
    std::vector<double> chords_vect = _geometry.get_chords_vect();
    std::vector<double> twists_vect = _geometry.get_twists_vect();
    double collective_pitch = _geometry.get_collective_pitch();
    double radius_hub = _geometry.get_radius_hub();
    double radius_tip = _geometry.get_radius_tip();

    if (n_elements < 1 || n_blades < 1 ||
        radius_vect.size() != n_elements ||
        chords_vect.size() != n_elements ||
        twists_vect.size() != n_elements ||
        !(radius_tip > radius_hub) ||
        radius_hub < 0.0)
        throw std::runtime_error("BEMT Solver: invalid geometry");

    // Assumption: the elements are equidistant and radius_vect contains their centers
    double dr = (radius_tip - radius_hub) / static_cast<double>(n_elements);

    for (std::size_t i = 0; i < n_elements; i++)
    {
        if (!(radius_vect[i] > 0.0) ||
            !(radius_vect[i] > radius_hub) ||
            !(radius_vect[i] < radius_tip) ||
            !(chords_vect[i] > 0.0) ||
            !std::isfinite(radius_vect[i]) ||
            !std::isfinite(chords_vect[i]) ||
            !std::isfinite(twists_vect[i]))
            throw std::runtime_error("BEMT Solver: invalid blade element geometry");

        double expected_radius = radius_hub + (static_cast<double>(i) + 0.5) * dr;

    }

    // Freestream parameters:
    double rho = _freestream.get_density();
    double mu = _freestream.get_dynamic_viscosity();
    double vinf = _freestream.get_vinf();
    double Omega = _freestream.get_Omega();

    if (!(rho > 0.0) || !(mu > 0.0) ||
        !std::isfinite(rho) || !std::isfinite(mu) ||
        !std::isfinite(vinf) || !std::isfinite(Omega) ||
        vinf < 0.0 || !(Omega > 0.0))
        throw std::runtime_error("BEMT Solver: invalid freestream parameters");

    // Initialization:
    va2.assign(n_elements, 0.0);
    vu2.assign(n_elements, 0.0);
    vu2plus.assign(n_elements, 0.0);
    va3.assign(n_elements, 0.0);
    wa2.assign(n_elements, 0.0);
    wu2.assign(n_elements, 0.0);
    w2.assign(n_elements, 0.0);
    beta2.assign(n_elements, 0.0);
    aoa_section.assign(n_elements, 0.0);
    Re_section.assign(n_elements, 0.0);
    dm_dot.assign(n_elements, 0.0);
    dL.assign(n_elements, 0.0);
    dD.assign(n_elements, 0.0);
    dT.assign(n_elements, 0.0);
    dC.assign(n_elements, 0.0);

    _thrust = 0.0;
    _torque = 0.0;
    _power = 0.0;

    for (std::size_t i = 0; i < n_elements; i++)
    {
        double va3_residual = 1000.0;
        double vu2plus_residual = 1000.0;

        // Initial estimate for the downstream axial velocity
        va3[i] = vinf;
        vu2plus[i] = 0.0;

        std::size_t iter = 0;

        double va3_update = va3[i];
        double vu2plus_update = vu2plus[i];

        while (iter < _max_iter && (va3_residual > _tol || vu2plus_residual > _tol))
        {
            // Velocity components at the disk:
            va2[i] = (vinf + va3[i]) / 2.0;
            wa2[i] = va2[i];
            vu2[i] = vu2plus[i] / 2.0;
            wu2[i] = vu2[i] - Omega * radius_vect[i];

            // Local mass flow from the axial velocity:
            dm_dot[i] = 2.0 * 3.141592653589793 * radius_vect[i] * dr * rho * va2[i];

            // Velocity magnitude from the relative flow velocities:
            w2[i] = sqrt(wa2[i] * wa2[i] + wu2[i] * wu2[i]);
            beta2[i] = atan2(wu2[i], wa2[i]);

            // Local angle of attack and Reynolds:
            aoa_section[i] = collective_pitch + twists_vect[i] - (3.141592653589793 / 2.0 + beta2[i]);

            Re_section[i] = rho * w2[i] * chords_vect[i] / mu;

            // Lift and drag coefficients from the polars, then converted in force contributions:
            auto [cl, cd] = _polar_interpolator(Re_section[i], aoa_section[i]);


            if (!std::isfinite(cl) || !std::isfinite(cd))
                throw std::runtime_error("BEMT Solver: invalid polar coefficients");

            dL[i] = cl * chords_vect[i] * 0.5 * rho * w2[i] * w2[i] * dr;
            dD[i] = cd * chords_vect[i] * 0.5 * rho * w2[i] * w2[i] * dr;


            // Thrust and torque contributions:
            dT[i] = -static_cast<double>(n_blades) * (dL[i] * sin(beta2[i]) + dD[i] * cos(beta2[i]));
            dC[i] = radius_vect[i] * n_blades *
                    (dL[i] * cos(beta2[i]) - dD[i] * sin(beta2[i]));

            double dFa = dT[i];
            double dFu = dC[i] / radius_vect[i];

            // Absolute velocity components update:
            va3_update = vinf + dFa / dm_dot[i];
            vu2plus_update = dFu / dm_dot[i];


            if (!std::isfinite(va3_update) || !std::isfinite(vu2plus_update))
                throw std::runtime_error("BEMT Solver: invalid velocity update at element " + std::to_string(i) + " iteration " + std::to_string(iter));

            // Convergence residuals:
            va3_residual = std::abs(va3_update - va3[i]);
            vu2plus_residual = std::abs(vu2plus_update - vu2plus[i]);

            // Update va3 and vu2plus:
            va3[i] = va3_update;
            vu2plus[i] = vu2plus_update;

            iter++;
        }

        if (va3_residual > _tol || vu2plus_residual > _tol)
        {
            std::cout << "The BEMT solver did not converge on element "
                      << i
                      << std::endl;

            throw std::runtime_error("BEMT Solver: maximum iterations reached");
        }
    }

    post();
}

void Solver::post()
{
    // Total thrust, torque and consumed power:
    _thrust = 0.0;
    _torque = 0.0;

    for (std::size_t i = 0; i < dT.size(); i++)
    {
        _thrust += dT[i];
        _torque += dC[i];
    }

    _power = _torque * _freestream.get_Omega();

    std::cout << std::endl;
    std::cout << "BEMT results:" << std::endl;
    std::cout << "Thrust: " << _thrust << " N" << std::endl;
    std::cout << "Torque: " << _torque << " Nm" << std::endl;
    std::cout << "Power: " << _power << " W" << std::endl;
}

} // namespace bemt