"""Test BEMT Python/C++ interface."""

import numpy as np

import bemt


# Geometry

radius_vect = np.array([0.2, 0.5, 0.8, 1.0])

chords_vect = np.array([0.15, 0.13, 0.10, 0.06])

twists_vect = np.deg2rad([35.0, 25.0, 15.0, 10.0])

n_elements = 50


# Mesh generation

r, chord, twist = bemt.generate_bemt_mesh(
    radius_vect,
    chords_vect,
    twists_vect,
    n_elements=n_elements
)


# Polar interpolation

def polar_interpolator(Re, alpha):

    cl = 2.0 * np.pi * alpha
    cd = 0.01 + 0.01 * alpha**2

    return cl, cd

# Configuration

pycfg = {

    "geometry": {
        "radius_vect": r.tolist(),
        "chords_vect": chord.tolist(),
        "twists_vect": twist.tolist(),
        "radius_hub": 0.2,
        "radius_tip": 1.0,
        "collective_pitch": 0.0,
        "n_elements": n_elements,
        "n_blades": 2,
    },

    "freestream": {
        "minf": 0.1,
        "altitude": 0.0,
        "Omega": 200.0,
        "aoa": 0.0,
    },

    "solver": {
        "max_iter": 100,
        "tol": 1e-6,
    },
}


cfg = bemt.parse_config(pycfg)


# Driver

driver = bemt.Driver(polar_interpolator, cfg)

driver.run()