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
        .def_readwrite("airfoil_thickness_ratio", &bemt::GeomConfig::airfoil_thickness_ratio)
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


    // Performance map configuration

    py::class_<bemt::PerformanceMapConfig>(m, "PerformanceMapConfig")
        .def(py::init<>())
        .def_readwrite("vinf_vect", &bemt::PerformanceMapConfig::vinf_vect)
        .def_readwrite("Omega_vect", &bemt::PerformanceMapConfig::Omega_vect)
        .def_readwrite("collective_pitch_vect", &bemt::PerformanceMapConfig::collective_pitch_vect)
        .def_readwrite("altitude_vect", &bemt::PerformanceMapConfig::altitude_vect);

    // Wake configuration

    py::class_<bemt::WakeConfig>(m, "WakeConfig")
        .def(py::init<>())
        .def_readwrite("method", &bemt::WakeConfig::method);

    // Global configuration

    py::class_<bemt::Config>(m, "Config")
        .def(py::init<>())
        .def_readwrite("freestream", &bemt::Config::freestream)
        .def_readwrite("geometry", &bemt::Config::geometry)
        .def_readwrite("solver", &bemt::Config::solver)
        .def_readwrite("polars", &bemt::Config::polars)
        .def_readwrite("performance_map", &bemt::Config::performance_map)
        .def_readwrite("wake", &bemt::Config::wake);

    py::class_<bemt::Wake>(m, "Wake")
        .def("get_coordinates", &bemt::Wake::get_coordinates)
        .def("get_axial_velocity", &bemt::Wake::get_axial_velocity)
        .def("get_radial_velocity", &bemt::Wake::get_radial_velocity)
        .def("get_tangential_velocity", &bemt::Wake::get_tangential_velocity);

    // Driver
    
    py::class_<bemt::Driver>(m, "Driver")
        .def(py::init<bemt::Config>())
        .def("run", &bemt::Driver::run)
        .def("run_performance_map", &bemt::Driver::run_performance_map)
        .def("compute_wake", &bemt::Driver::compute_wake)
        .def("get_thrust", &bemt::Driver::get_thrust)
        .def("get_torque", &bemt::Driver::get_torque)
        .def("get_power", &bemt::Driver::get_power)
        .def("get_dT", &bemt::Driver::get_dT)
        .def("get_dC", &bemt::Driver::get_dC)
        .def("get_map_vinf", &bemt::Driver::get_map_vinf)
        .def("get_map_Omega", &bemt::Driver::get_map_Omega)
        .def("get_map_collective_pitch", &bemt::Driver::get_map_collective_pitch)
        .def("get_map_altitude", &bemt::Driver::get_map_altitude)
        .def("get_map_thrust", &bemt::Driver::get_map_thrust)
        .def("get_map_torque", &bemt::Driver::get_map_torque)
        .def("get_map_power", &bemt::Driver::get_map_power)
        .def("get_map_J", &bemt::Driver::get_map_J)
        .def("get_map_CT", &bemt::Driver::get_map_CT)
        .def("get_map_CP", &bemt::Driver::get_map_CP)
        .def("get_map_efficiency", &bemt::Driver::get_map_efficiency)
        .def("get_va3", &bemt::Driver::get_va3)
        .def("get_cl", &bemt::Driver::get_cl)
        .def("get_cd", &bemt::Driver::get_cd)
        .def("get_alpha", &bemt::Driver::get_alpha)
        .def("get_Re", &bemt::Driver::get_Re);
}