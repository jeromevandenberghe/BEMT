#ifndef BEMT_H
#define BEMT_H

namespace bemt
{

// Config
struct GeomConfig;
struct FreestreamConfig;
struct Config;

// Operators
class Geometry;
class GeometryOperator;

// Physics
class Freestream;
class Polar;

// Solver
class Solver;
class StationSolver;
class PropSolver;

// Driver
class Driver;

} // namespace bemt

#endif