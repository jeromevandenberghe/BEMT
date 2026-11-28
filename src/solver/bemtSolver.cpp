// This file aims at solving the blade element momentum theory on propellers to evaluate their 
// performance. Corrections for the Prandtl tip losses and the compressibility effects are implemented.

// References:
// - Hillewaert, K. (2025). Aerospace Propulsion - Theory.Course AERO0014, University of Liege, academic year 2024-2025.Chapter 2: Propeller Engines.
// - KAPANIA, Rakesh K., SCHETZ, Joseph A., MALLIK, Wrik, et al. Multidisciplinary design optimization 
// and cruise mach number study of truss-braced wing aircraft. 2018.


#include "bemt/solver/bemtSolver.h"

#include <iostream>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <algorithm>

namespace bemt
{

Solver::Solver(const Polar& polar,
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
      _polar(polar)
{
    if (_max_iter == 0 || !(_tol > 0.0) || !std::isfinite(_tol))
        throw std::invalid_argument("BEMT Solver: invalid convergence parameters");
}

void Solver::solve(bool verbose)
{
    if (verbose)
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
    }

    // Geometrical parameters:
    std::size_t n_elements = _geometry.get_n_elements();
    std::size_t n_blades = _geometry.get_n_blades();
    const std::vector<double>& radius_vect = _geometry.get_radius_vect();
    const std::vector<double>& chords_vect = _geometry.get_chords_vect();
    const std::vector<double>& twists_vect = _geometry.get_twists_vect();
    double collective_pitch = _geometry.get_collective_pitch();
    double radius_hub = _geometry.get_radius_hub();
    double radius_tip = _geometry.get_radius_tip();
    double thickness_ratio = _geometry.get_airfoil_thickness_ratio();

    if (n_elements < 2 || n_blades < 1 ||
        radius_vect.size() != n_elements ||
        chords_vect.size() != n_elements ||
        twists_vect.size() != n_elements ||
        !(radius_tip > radius_hub) ||
        radius_hub < 0.0)
        throw std::runtime_error("BEMT Solver: invalid geometry");

    if (!(thickness_ratio > 0.0) || !(thickness_ratio < 1.0) || !std::isfinite(thickness_ratio))
        throw std::runtime_error("BEMT Solver: invalid airfoil thickness ratio");

    // Assumption: the elements are equidistant
    double dr = (radius_tip - radius_hub) / static_cast<double>(n_elements - 1);

    // Freestream parameters:
    double rho = _freestream.get_density();
    double mu = _freestream.get_dynamic_viscosity();
    // double vinf = _freestream.get_vinf();
    double vinf = _freestream.get_vinf_axial();
    double Omega = _freestream.get_Omega();
    double vinf_transverse = _freestream.get_vinf_transverse();
    double a_sound = _freestream.get_speed_of_sound();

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
    cl_section.assign(n_elements, 0.0);
    cd_section.assign(n_elements, 0.0);

    _thrust = 0.0;
    _torque = 0.0;
    _power = 0.0;

    // Constant parameters:
    const double pi = 3.141592653589793;
    const std::size_t n_azimuth = 72;
    const double dpsi = 2.0 * pi / static_cast<double>(n_azimuth);
    const double rho_mu = rho / mu;
    const double half_rho_dr = 0.5 * rho * dr;
    const double mass_flow_coeff = 2.0 * pi * dr * rho;
    const double n_blades_double = static_cast<double>(n_blades);

    for (std::size_t i = 0; i < n_elements; i++)
    {
        // Blade element parameters:
        double radius = radius_vect[i];
        double chord = chords_vect[i];
        double twist = twists_vect[i];

        double Omega_r = Omega * radius;
        double reynolds_coeff = rho_mu * chord;
        double lift_drag_coeff = half_rho_dr * chord;
        double mass_flow_coeff_i = mass_flow_coeff * radius;
        double pitch_angle = collective_pitch + twist - pi / 2.0;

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
            va2[i] = 0.5 * (vinf + va3[i]);
            wa2[i] = va2[i];
            vu2[i] = 0.5 * vu2plus[i];
            wu2[i] = vu2[i] - Omega_r;

            // Local mass flow from the axial velocity:
            dm_dot[i] = mass_flow_coeff_i * va2[i];

            if (!(dm_dot[i] > 0.0) || !std::isfinite(dm_dot[i]))
                throw std::runtime_error("BEMT Solver: invalid mass flow at element " + std::to_string(i));

            // Velocity magnitude from the relative flow velocities:
            w2[i] = std::hypot(wa2[i], wu2[i]);
            beta2[i] = std::atan2(wu2[i], wa2[i]);

            if (!(w2[i] > 0.0) || !std::isfinite(w2[i]))
                throw std::runtime_error("BEMT Solver: invalid relative velocity");

            // Prandtl tip-loss factor:
            double sin_phi = std::max(std::abs(wa2[i]) / w2[i], 1e-8);
            double f = 0.5 * n_blades_double * (radius_tip - radius) / (radius * sin_phi);
            double F = std::max(2.0 / pi * std::acos(std::exp(-f)), 0.001);

            // Local angle of attack, Reynolds and Mach:
            aoa_section[i] = pitch_angle - beta2[i];
            Re_section[i] = reynolds_coeff * w2[i];

            double Mach = w2[i] / a_sound;

            // Lift and drag coefficients from incompressible polars:
            auto [cl, cd] = _polar.interpolate(Re_section[i], aoa_section[i]);

            // // Subsonic compressibility correction:
            if (Mach < 1.0)
            {
                double beta = std::sqrt(1.0 - Mach * Mach);
                // cl /= beta;
            }
            else {
                throw std::runtime_error("BEMT Solver: sonic limit reached. The bemt cannot give an output");
            }

            // Drag divergence correction:
            double kappa = 0.87; // Conventional airfoil assumption. 0.95 if supercritical
            // kappa = 0.95;
            double M_DD = kappa - thickness_ratio - std::abs(cl) / 10.0;
            double M_crit = M_DD - 0.1077;

            if (Mach > M_crit)
                cd += 20.0 * std::pow(Mach - M_crit, 4.0);
            

            double dynamic_coeff = lift_drag_coeff * w2[i] * w2[i];

            dL[i] = cl * dynamic_coeff;
            dD[i] = cd * dynamic_coeff;

            // Thrust and torque contributions:
            double sin_beta = sin(beta2[i]);
            double cos_beta = cos(beta2[i]);

            dT[i] = -n_blades_double * (dL[i] * sin_beta + dD[i] * cos_beta);
            dC[i] = radius * n_blades_double * (dL[i] * cos_beta - dD[i] * sin_beta);

            double dFa = dT[i];
            double dFu = dC[i] / radius;

            // Absolute velocity components update:
            va3_update = vinf + dFa / (F * dm_dot[i]);
            vu2plus_update = dFu / (F * dm_dot[i]);

            if (!std::isfinite(va3_update) || !std::isfinite(vu2plus_update))
                throw std::runtime_error("BEMT Solver: invalid velocity update at element " + std::to_string(i) + " iteration " + std::to_string(iter));

            // Convergence residuals:
            va3_residual = std::abs(va3_update - va3[i]);
            vu2plus_residual = std::abs(vu2plus_update - vu2plus[i]);

            // Update va3 and vu2plus:
            const double relaxation = 0.2;

            va3[i] += relaxation * (va3_update - va3[i]);
            vu2plus[i] += relaxation * (vu2plus_update - vu2plus[i]);

            iter++;
        }

        if (va3_residual > _tol || vu2plus_residual > _tol)
        {
            if (verbose)
                std::cout << "The BEMT solver did not converge on element "
                          << i
                          << std::endl;

            throw std::runtime_error("BEMT Solver: maximum iterations reached");
        }

        // Recompute the aerodynamic quantities at the converged velocities:
        va2[i] = 0.5 * (vinf + va3[i]);
        wa2[i] = va2[i];
        vu2[i] = 0.5 * vu2plus[i];
        wu2[i] = vu2[i] - Omega_r;

        dm_dot[i] = mass_flow_coeff_i * va2[i];
        
        // Relative velocity magnitude:
        w2[i] = sqrt(wa2[i] * wa2[i] + wu2[i] * wu2[i]);
        beta2[i] = atan2(wu2[i], wa2[i]);

        if (!(w2[i] > 0.0) || !std::isfinite(w2[i]))
            throw std::runtime_error("BEMT Solver: invalid relative velocity");

        // Prandtl tip-loss factor:
        double sin_phi = std::max(std::abs(wa2[i]) / w2[i], 1e-8);
        double f = 0.5 * n_blades_double * (radius_tip - radius) / (radius * sin_phi);
        double F = std::max(2.0 / pi * std::acos(std::exp(-f)), 0.001);


        aoa_section[i] = pitch_angle - beta2[i];
        Re_section[i] = reynolds_coeff * w2[i];
        double Mach = w2[i] / a_sound;

        auto [cl, cd] = _polar.interpolate(Re_section[i], aoa_section[i]);

        if (!std::isfinite(cl) || !std::isfinite(cd))
            throw std::runtime_error("BEMT Solver: invalid polar coefficients");

        // Subsonic compressibility correction:
        if (Mach >= 1.0 || !std::isfinite(Mach))
            throw std::runtime_error("BEMT Solver: invalid Mach number");

        double beta = std::sqrt(1.0 - Mach * Mach);
        // cl /= beta;

        // Drag divergence correction:
        double kappa = 0.87;
        // kappa = 0.95 for supercritical airfoils;
        double M_DD = kappa - thickness_ratio - std::abs(cl) / 10.0;
        double M_crit = M_DD - 0.1077;

        if (Mach > M_crit)
            cd += 20.0 * std::pow(Mach - M_crit, 4.0);

        cl_section[i] = cl;
        cd_section[i] = cd;

        double dynamic_coeff = lift_drag_coeff * w2[i] * w2[i];

        dL[i] = cl * dynamic_coeff;
        dD[i] = cd * dynamic_coeff;

        double sin_beta = sin(beta2[i]);
        double cos_beta = cos(beta2[i]);

        dT[i] = -n_blades_double * (dL[i] * sin_beta + dD[i] * cos_beta);
        dC[i] = radius * n_blades_double * (dL[i] * cos_beta - dD[i] * sin_beta);
    }

    post();
}

void Solver::post()
{
    // Total thrust, torque and consumed power:
    _thrust = 0.0;
    _torque = 0.0;

    for (std::size_t i = 0; i < dT.size() - 1; i++)
    {
        _thrust += 0.5 * (dT[i] + dT[i + 1]);
        _torque += 0.5 * (dC[i] + dC[i + 1]);
    }

    _power = _torque * _freestream.get_Omega();

}

} // namespace bemt