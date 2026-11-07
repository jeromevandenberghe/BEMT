#ifndef BEMTCONFIG_H
#define BEMTCONFIG_H

#include <cstddef>
#include <vector>
#include <string>

namespace bemt
{

struct GeomConfig
{
    std::vector<double> radius_vect;
    std::vector<double> chords_vect;
    std::vector<double> twists_vect;

    double radius_hub = 0.0;
    double radius_tip = 0.0;
    double collective_pitch = 0.0;
    double airfoil_thickness_ratio = 0.12;

    std::size_t n_elements = 50;
    std::size_t n_blades = 2;
};

struct PolarConfig
{
    std::vector<double> Re_vect;
    std::vector<double> alpha_vect;
    std::vector<double> cl_matrix;
    std::vector<double> cd_matrix;
};

struct FreestreamConfig
{
    double vinf = 0.0;
    double altitude = 0.0;
    double Omega = 0.0;
    double aoa = 0.0;
};

struct PerformanceMapConfig
{
    std::vector<double> vinf_vect;
    std::vector<double> Omega_vect;
    std::vector<double> collective_pitch_vect;
    std::vector<double> altitude_vect;
};

struct WakeConfig
{
    std::string method = "ConwayJohnson";
};

struct SolverConfig
{
    std::size_t max_iter = 100;
    double tol = 1e-4;
};

struct Config
{
    FreestreamConfig freestream;
    GeomConfig geometry;
    PolarConfig polars;
    SolverConfig solver;
    PerformanceMapConfig performance_map;
    WakeConfig wake;
};

} // namespace bemt

#endif