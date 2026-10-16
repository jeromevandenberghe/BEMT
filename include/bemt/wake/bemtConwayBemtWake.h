#ifndef BEMTCONWAYBEMTWAKE_H
#define BEMTCONWAYBEMTWAKE_H

#include "bemt/wake/bemtWake.h"
#include "bemt/solver/bemtSolver.h"

#include <vector>

namespace bemt
{

class ConwayBemtWake
{
private:

    const Solver& _solver;
    const Freestream& _freestream;
    const Geometry& _geometry;

    void compute_conway(
        const std::vector<double>& coordinates,
        std::vector<double>& va,
        std::vector<double>& vr) const;

    void compute_bemt(
        const std::vector<double>& coordinates,
        std::vector<double>& vu) const;

public:

    ConwayBemtWake(
        const Solver& solver,
        const Freestream& freestream,
        const Geometry& geometry);

    void compute(Wake& wake) const;

};

} // namespace bemt

#endif