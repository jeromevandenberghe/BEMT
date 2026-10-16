#ifndef BEMTCONWAYJOHNSONWAKE_H
#define BEMTCONWAYJOHNSONWAKE_H

#include "bemt/wake/bemtWake.h"
#include "bemt/solver/bemtSolver.h"

#include <vector>

namespace bemt
{

class ConwayJohnsonWake
{
private:

    const Solver& _solver;
    const Freestream& _freestream;
    const Geometry& _geometry;

    void compute_conway(
        const std::vector<double>& coordinates,
        std::vector<double>& va,
        std::vector<double>& vr) const;

    void compute_johnson(
        const std::vector<double>& coordinates,
        std::vector<double>& vu) const;

public:

    ConwayJohnsonWake(
        const Solver& solver,
        const Freestream& freestream,
        const Geometry& geometry);

    void compute(Wake& wake) const;

};

} // namespace bemt

#endif