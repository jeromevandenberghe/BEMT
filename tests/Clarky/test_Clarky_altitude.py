"""Test BEMT vs bemt project 2026 of the aerospace propulsion course."""

import numpy as np
import time
import matplotlib.pyplot as plt

import bemt
from clarkypolarsRe import clarkypolarsRe


altitudes = np.array([0.0, 1000.0, 2000.0, 3000.0, 5000.0, 10000.0, 12000.0])
etas = np.zeros_like(altitudes)

for i in range(len(altitudes)):

    # Geometry

    n_blades = 3

    R_tip = 1.7 / 2.0
    R_hub = 0.3 / 2.0

    r_R_vect = np.array([
        0.1765, 0.2198, 0.2632, 0.3065, 0.3498,
        0.3932, 0.4365, 0.4799, 0.5232, 0.5666,
        0.6099, 0.6533, 0.6966, 0.7399, 0.7833,
        0.8266, 0.8700, 0.9133, 0.9567, 1.0000
    ])

    radius_vect = r_R_vect * R_tip

    chords_vect = np.array([
        0.03728, 0.04498, 0.04976, 0.05215, 0.05281,
        0.05228, 0.05322, 0.05138, 0.04924, 0.04690,
        0.04442, 0.04183, 0.03913, 0.03627, 0.03319,
        0.02857, 0.02487, 0.02043, 0.01454, 0.00000
    ])

    twists_vect = np.deg2rad([
        60.0675, 54.0054, 48.8684, 44.5255, 40.8457,
        37.7121, 34.6227, 32.3054, 30.2916, 28.5294,
        26.9773, 25.6017, 24.3754, 23.2764, 22.2866,
        21.7949, 20.9809, 20.2382, 19.5580, 19.3370
    ])

    collective_pitch = 0.0
    n_elements = 40


    # Mesh generation

    r, chord, twist = bemt.generate_bemt_mesh(
        radius_vect,
        chords_vect,
        twists_vect,
        n_elements=n_elements
    )


    # Polar data

    Re_vect, alpha_vect, cl_matrix, cd_matrix = clarkypolarsRe()


    # Configuration

    pycfg = {

        "geometry": {
            "radius_vect": r.tolist(),
            "chords_vect": chord.tolist(),
            "twists_vect": twist.tolist(),
            "radius_hub": R_hub,
            "radius_tip": R_tip,
            "collective_pitch": collective_pitch,
            "airfoil_thickness_ratio": 0.12,
            "n_elements": n_elements,
            "n_blades": n_blades,
        },

        "performance_map": {
        "vinf_vect": np.linspace(40.0, 200.0, 60).tolist(),
        "Omega_vect": [2100.0 * 2.0 * np.pi / 60.0],
        "collective_pitch_vect": np.deg2rad([0.0, 10.0, 20.0, 30.0]).tolist(),
        "altitude_vect": [0.0],
    },

        "polars": {
        "Re_vect": Re_vect.tolist(),
        "alpha_vect": alpha_vect.tolist(),
        "cl_matrix": cl_matrix.ravel(order="C").tolist(),
        "cd_matrix": cd_matrix.ravel(order="C").tolist(),
        },

        "freestream": {
            "vinf": 45.0,
            "altitude": altitudes[i],
            # "Omega": 2100.0 * 2.0 * np.pi / 60.0,
            "Omega": 3100.0 * 2.0 * np.pi / 60.0,
            "aoa": 0.0,
        },

        "solver": {
            "max_iter": 1000,
            "tol": 1e-6,
        },
    }


    cfg = bemt.parse_config(pycfg)


    # Driver

    driver = bemt.Driver(cfg)

    driver.run()


    thrust = driver.get_thrust()
    power = driver.get_power()
    velocity = 45.0

    eta = thrust * velocity / power

    etas[i] = eta 


plt.plot(altitudes, etas)
plt.ylabel('Efficiency (-)')
plt.xlabel('Altitude (m)')
plt.show()

