#include "bemt/solver/bemtSolver.h"

#include <iostream>

namespace bemt
{

Solver::Solver(const Freestream& freestream,
               const Geometry& geometry,
               std::size_t max_iter,
               double tol)
    : _freestream(freestream),
      _geometry(geometry),
      _max_iter(max_iter),
      _tol(tol)
{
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

    post();
}

void Solver::post()
{
}

} // namespace bemt