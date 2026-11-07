#include "bemt/driver/bemtDriver.h"

#include <utility>
#include <stdexcept>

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
        _cfg.geometry.airfoil_thickness_ratio,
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

Wake Driver::compute_wake(const std::vector<double>& coordinates) const
{
    Wake wake(coordinates);

    if (_cfg.wake.method == "ConwayJohnson")
    {
        ConwayJohnsonWake model(_solver, _freestream, _geometry);
        model.compute(wake);
    }
    else if (_cfg.wake.method == "ConwayBemt")
    {
        ConwayBemtWake model(_solver, _freestream, _geometry);
        model.compute(wake);
    }
    else
    {
        throw std::invalid_argument("BEMT Wake: unknown method " + _cfg.wake.method);
    }

    return wake;
}

void Driver::run_performance_map()
{
    _performance_map.run();
}

} // namespace bemt