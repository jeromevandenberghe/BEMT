cmake_minimum_required(VERSION 3.15)

project(
    BEMT
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# ---------------------------------------------------------------------------
# C++ library
# ---------------------------------------------------------------------------

add_library(bemt_core
    src/driver/bemtDriver.cpp
    src/driver/bemtConfig.cpp

    src/geometry/bemtGeometry.cpp
    src/geometry/bemtGeometryOperator.cpp

    src/physics/bemtFreestream.cpp
    src/physics/bemtPolar.cpp

    src/solver/bemtSolver.cpp

    src/wake/bemtWake.cpp
    src/wake/bemtConwayJohnsonWake.cpp
    src/wake/bemtConwayBemtWake.cpp

    src/performance/bemtPerformanceMap.cpp
)

target_include_directories(bemt_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# ---------------------------------------------------------------------------
# Python / pybind11
# ---------------------------------------------------------------------------

set(Python_FIND_VIRTUALENV FIRST)

find_package(
    Python
    COMPONENTS Interpreter Development
    REQUIRED
)

execute_process(
    COMMAND "${Python_EXECUTABLE}" -m pybind11 --cmakedir
    OUTPUT_VARIABLE pybind11_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

find_package(
    pybind11
    CONFIG
    REQUIRED
    PATHS "${pybind11_DIR}"
)

pybind11_add_module(_bemt
    python/bindings.cpp
)

target_link_libraries(_bemt
    PRIVATE
        bemt_core
)

install(
    TARGETS _bemt
    DESTINATION bemt
)
