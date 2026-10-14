#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/functional.h>

#include "bemt/driver/bemtConfig.h"
#include "bemt/driver/bemtDriver.h"

namespace py = pybind11;

PYBIND11_MODULE(_bemt, m)
{
    m.doc() = "Python interface for BEMT";

    // Geometry configuration

    py::class_<bemt::GeomConfig>(m, "GeomConfig")
        .def(py::init<>())
        .def_readwrite("radius_vect", &bemt::GeomConfig::radius_vect)
        .def_readwrite("chords_vect", &bemt::GeomConfig::chords_vect)
        .def_readwrite("twists_vect", &bemt::GeomConfig::twists_vect)
        .def_readwrite("radius_hub", &bemt::GeomConfig::radius_hub)
        .def_readwrite("radius_tip", &bemt::GeomConfig::radius_tip)
        .def_readwrite("collective_pitch", &bemt::GeomConfig::collective_pitch)
        .def_readwrite("n_elements", &bemt::GeomConfig::n_elements)
        .def_readwrite("n_blades", &bemt::GeomConfig::n_blades);

    // Freestream configuration

    py::class_<bemt::FreestreamConfig>(m, "FreestreamConfig")
        .def(py::init<>())
        .def_readwrite("vinf", &bemt::FreestreamConfig::vinf)
        .def_readwrite("altitude", &bemt::FreestreamConfig::altitude)
        .def_readwrite("Omega", &bemt::FreestreamConfig::Omega)
        .def_readwrite("aoa", &bemt::FreestreamConfig::aoa);

    // Solver configuration

    py::class_<bemt::SolverConfig>(m, "SolverConfig")
        .def(py::init<>())
        .def_readwrite("max_iter", &bemt::SolverConfig::max_iter)
        .def_readwrite("tol", &bemt::SolverConfig::tol);
    
    // Polar configuration

    py::class_<bemt::PolarConfig>(m, "PolarConfig")
        .def(py::init<>())
        .def_readwrite("Re_vect", &bemt::PolarConfig::Re_vect)
        .def_readwrite("alpha_vect", &bemt::PolarConfig::alpha_vect)
        .def_readwrite("cl_matrix", &bemt::PolarConfig::cl_matrix)
        .def_readwrite("cd_matrix", &bemt::PolarConfig::cd_matrix);


    // Global configuration

    py::class_<bemt::Config>(m, "Config")
        .def(py::init<>())
        .def_readwrite("freestream", &bemt::Config::freestream)
        .def_readwrite("geometry", &bemt::Config::geometry)
        .def_readwrite("solver", &bemt::Config::solver)
        .def_readwrite("polars", &bemt::Config::polars);

    // Driver
    
    py::class_<bemt::Driver>(m, "Driver")
        .def(py::init<bemt::Config>())
        .def("run", &bemt::Driver::run)
        .def("get_thrust", &bemt::Driver::get_thrust)
        .def("get_torque", &bemt::Driver::get_torque)
        .def("get_power", &bemt::Driver::get_power)
        .def("get_dT", &bemt::Driver::get_dT)
        .def("get_dC", &bemt::Driver::get_dC);
}