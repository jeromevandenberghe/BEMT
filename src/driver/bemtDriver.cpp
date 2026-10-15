#include "bemt/driver/bemtDriver.h"

#include <utility>

namespace bemt
{

Driver::Driver(Config cfg)
    : _cfg(std::move(cfg)),
      _freestream(
        _cfg.freestream.aoa,
        _cfg.freestream.vinf,
        _cfg.freestream.altitude,
        _cfg.freestream.Omega
    ),
      _geom_oper(
          _cfg.geometry.radius_vect,
          _cfg.geometry.chords_vect,
          _cfg.geometry.twists_vect,
          _cfg.geometry.radius_hub,
          _cfg.geometry.radius_tip,
          _cfg.geometry.collective_pitch,
          _cfg.geometry.n_elements,
          _cfg.geometry.n_blades
      ),
      _geometry(),
      _polar(
          _cfg.polars.Re_vect,
          _cfg.polars.alpha_vect,
          _cfg.polars.cl_matrix,
          _cfg.polars.cd_matrix
      ),
      _solver(
          _polar,
          _freestream,
          _geometry,
          _cfg.solver.max_iter,
          _cfg.solver.tol
      ),
      _performance_map(
          _geometry,
          _polar,
          _cfg.solver,
          _cfg.performance_map,
          _cfg.freestream.aoa
      )
{
    initialize();
}

void Driver::initialize()
{
    _geometry = _geom_oper.compute_geometry();
}

void Driver::run()
{
    _solver.solve();
}

void Driver::run_performance_map()
{
    _performance_map.run();
}

} // namespace bemt