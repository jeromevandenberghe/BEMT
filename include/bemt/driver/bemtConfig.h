#ifndef BEMTCONFIG_H
#define BEMTCONFIG_H

#include <cstddef>
#include <vector>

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

    std::size_t n_elements = 50;
    std::size_t n_blades = 2;
};

struct FreestreamConfig
{
    double vinf = 0.0;
    double altitude = 0.0;
    double Omega = 0.0;
    double aoa = 0.0;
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
    SolverConfig solver;
};

} // namespace bemt

#endif