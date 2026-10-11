#ifndef BEMTSOLVER_H
#define BEMTSOLVER_H

#include "bemt/geometry/bemtGeometry.h"
#include "bemt/physics/bemtFreestream.h"

#include <cstddef>

namespace bemt
{

class Solver
{
protected:

    const Freestream& _freestream;
    const Geometry& _geometry;

    std::size_t _max_iter;
    double _tol;

public:

    Solver(const Freestream& freestream,
           const Geometry& geometry,
           std::size_t max_iter,
           double tol);

    void solve();

    void post();

};

} // namespace bemt

#endif