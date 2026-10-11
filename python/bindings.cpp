#include <pybind11/pybind11.h>
#include <pybind11/functional.h>

#include "bemt/driver/bemtDriver.h"

namespace py = pybind11;

PYBIND11_MODULE(_bemt, m)
{
    m.doc() = "Python interface for BEMT";

    py::class_<bemt::Driver>(m, "Driver")
        .def(py::init<bemt::PolarInterpolator>())
        .def("run", &bemt::Driver::run);
}