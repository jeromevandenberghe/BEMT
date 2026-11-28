// This file aims at evaluating the velocity field in the propeller wake. 
// The model is based on the Conway and Johnson Actuator Disk models. 
// References:

// -John T Conway. Analytical solutions for the actuator disk with variable radial distribution of load. Journal
// of Fluid Mechanics, 297:327–355, 1995.

// -Wayne Johnson. Helicopter theory. Dover Publications, 1994.

// -RESENDE, Gustavo Jorge, MALATESTA, Vinicius, SAVIO, Eng Marcos César, et al. Study of effects on the
// wing’s aerodynamic characteristics due to distributed propulsion over wingspan. International Council of the Aeronautical Sciences, 2022.


#include "bemt/wake/bemtConwayJohnsonWake.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace bemt
{

namespace
{

constexpr double pi = 3.14159265358979323846;

double interpolate(const std::vector<double>& x,
                   const std::vector<double>& y, double r)
{
    if (x.empty() || x.size() != y.size() || r < x.front() || r > x.back())
        return 0.0;
    if (r == x.back())
        return y.back();

    auto it = std::upper_bound(x.begin(), x.end(), r);
    std::size_t hi = static_cast<std::size_t>(it - x.begin());
    if (hi == 0)
        return y.front();
    std::size_t lo = hi - 1;
    double t = (r - x[lo]) / (x[hi] - x[lo]);
    return y[lo] + t * (y[hi] - y[lo]);
}

} // namespace

ConwayJohnsonWake::ConwayJohnsonWake(
    const Solver& solver,
    const Freestream& freestream,
    const Geometry& geometry)
    : _solver(solver),
      _freestream(freestream),
      _geometry(geometry)
{
}

void ConwayJohnsonWake::compute_conway(
    const std::vector<double>& coordinates,
    std::vector<double>& va,
    std::vector<double>& vr) const
{
    double thrust = _solver.get_thrust();
    double R = _geometry.get_radius_tip();
    double rho = _freestream.get_density();
    // double vinf = _freestream.get_vinf();
    double vinf = _freestream.get_vinf_axial();

    if (!(R > 0.0) || !(rho > 0.0) || thrust < 0.0)
        throw std::runtime_error("BEMT Conway: invalid thrust or geometry");

    double area = pi * R * R;
    double vi = -0.5 * vinf + std::sqrt(0.25 * vinf * vinf + thrust / (2.0 * rho * area));

    for (std::size_t p = 0; p < coordinates.size() / 3; ++p)
    {
        double x = coordinates[3*p];
        double r = std::hypot(coordinates[3*p + 1], coordinates[3*p + 2]);

        double B = R * R - r * r - x * x;
        double Q = std::sqrt(B * B + 4.0 * R * R * x * x);
        double alpha = std::sqrt(std::max(0.0, (Q + B) / (2.0 * R * R)));

        double d1 = std::hypot(x, R + r);
        double d2 = std::hypot(x, R - r);
        double argument = std::clamp(2.0 * R / (d1 + d2), 0.0, 1.0);
        double asin_term = std::asin(argument);

        double vz0 = vi * std::sqrt(std::max(0.0, 1.0 - r * r / (R * R)));

        if (x >= 0.0)
            va[p] = 2.0 * vz0 + vi * (-alpha + x / R * asin_term);
        else
            va[p] = vi * (alpha + x / R * asin_term);

        if (r > 1e-12 * R)
        {
            double radial_term = std::sqrt(std::max(0.0, (Q - B) / 2.0))
                               - std::abs(x) * alpha;

            vr[p] = vi / (2.0 * r) * radial_term
                  - vi * r / (2.0 * R) * asin_term;
        }
        else
        {
            vr[p] = 0.0;
        }
    }
}

void ConwayJohnsonWake::compute_johnson(
    const std::vector<double>& coordinates,
    std::vector<double>& vu) const
{
    double R = _geometry.get_radius_tip();
    double rhub = _geometry.get_radius_hub();
    double rho = _freestream.get_density();
    // double vinf = _freestream.get_vinf();
    double vinf = _freestream.get_vinf_axial();
    double Omega = _freestream.get_Omega();
    double thrust = _solver.get_thrust();

    if (!(R > 0.0) || !(rho > 0.0) || !(Omega > 0.0) || thrust < 0.0)
        throw std::runtime_error("BEMT Johnson: invalid operating conditions");

    double area = pi * R * R;
    double vi = -0.5 * vinf + std::sqrt(0.25 * vinf * vinf + thrust / (2.0 * rho * area));

    if (thrust == 0.0)
    {
        std::fill(vu.begin(), vu.end(), 0.0);
        return;
    }

    double ct_hover = thrust / (rho * area * Omega * Omega * R * R);
    double denominator = 1.0 + ct_hover * std::log(ct_hover) + 0.5 * ct_hover;

    if (!(denominator > 0.0))
        throw std::runtime_error("BEMT Johnson: invalid thrust coefficient");

    double vo = vi / std::sqrt(denominator);

    const auto& radii = _geometry.get_radius_vect();
    const auto& cl = _solver.get_cl_section();
    const auto& cd = _solver.get_cd_section();

    if (radii.empty() || cl.size() != radii.size() || cd.size() != radii.size())
        throw std::runtime_error("BEMT Johnson: solver must run before wake computation");

    for (std::size_t p = 0; p < coordinates.size() / 3; ++p)
    {
        double x = coordinates[3*p];
        double r = std::hypot(coordinates[3*p + 1], coordinates[3*p + 2]);

        if (x < 0.0 || r < rhub || r > R || r < radii.front() || r > radii.back())
        {
            vu[p] = 0.0;
            continue;
        }

        double cli = interpolate(radii, cl, r);
        double cdi = interpolate(radii, cd, r);

        if (std::abs(cli) < 1e-8)
            throw std::runtime_error("BEMT Johnson: Cl too close to zero");

        double axial = vinf + vo;
        double Omega_r = Omega * r;

        vu[p] = axial * vo * Omega_r / (Omega_r * Omega_r + axial * axial)
              + 2.0 * vo * cdi / cli;
    }
}

void ConwayJohnsonWake::compute(Wake& wake) const
{
    const auto& coordinates = wake.get_coordinates();
    std::size_t npoints = coordinates.size() / 3;

    std::vector<double> va(npoints, 0.0);
    std::vector<double> vr(npoints, 0.0);
    std::vector<double> vu(npoints, 0.0);

    compute_conway(coordinates, va, vr);
    compute_johnson(coordinates, vu);

    wake.set_velocities(va, vr, vu);
}

} // namespace bemt