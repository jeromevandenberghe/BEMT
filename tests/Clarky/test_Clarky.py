"""Test BEMT vs bemt project 2026 of the aerospace propulsion course."""

import numpy as np
import time

import bemt
from clarkypolarsRe import clarkypolarsRe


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
n_elements = 400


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
        "altitude": 0.0,
        "Omega": 2100.0 * 2.0 * np.pi / 60.0,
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


# Performance map

t1 = time.perf_counter()

driver.run_performance_map()

t2 = time.perf_counter()

print(f"\nPerformance map time: {t2 - t1:.6f} s")


# Performance map results

vinf_map = np.asarray(driver.get_map_vinf())
Omega_map = np.asarray(driver.get_map_Omega())
pitch_map = np.asarray(driver.get_map_collective_pitch())
altitude_map = np.asarray(driver.get_map_altitude())

T_map = np.asarray(driver.get_map_thrust())
Q_map = np.asarray(driver.get_map_torque())
P_map = np.asarray(driver.get_map_power())

J_map = np.asarray(driver.get_map_J())
CT_map = np.asarray(driver.get_map_CT())
CP_map = np.asarray(driver.get_map_CP())
eta_map = np.asarray(driver.get_map_efficiency())


# Performance map summary

n_cases = (
    len(pycfg["performance_map"]["vinf_vect"]) *
    len(pycfg["performance_map"]["Omega_vect"]) *
    len(pycfg["performance_map"]["collective_pitch_vect"]) *
    len(pycfg["performance_map"]["altitude_vect"])
)

print(f"\nTotal operating conditions: {n_cases}")
print(f"Valid operating conditions: {len(T_map)}")
print(f"Discarded operating conditions: {n_cases - len(T_map)}")

# Reference results from previous BEMT

T_ref = 524.363982
P_ref = 25955.336973
eta_ref = 0.909101

print("\nReference BEMT results:")
print(f"Thrust: {T_ref:.6f} N")
print(f"Power: {P_ref:.6f} W")
print(f"Efficiency: {eta_ref:.6f}")


# Reference radial distributions

r_R_ref = np.linspace(R_hub / R_tip, 1.0, 100)

dT_dr_ref = np.array([
    1.03505085e+02, 1.15699411e+02, 1.28421250e+02, 1.41594926e+02,
    1.55133167e+02, 1.68936815e+02, 1.83564311e+02, 1.98642509e+02,
    2.13935009e+02, 2.29351590e+02, 2.44794520e+02, 2.60941153e+02,
    2.77668407e+02, 2.94376540e+02, 3.10982277e+02, 3.27398342e+02,
    3.44227090e+02, 3.62031393e+02, 3.79620824e+02, 3.96922964e+02,
    4.13863745e+02, 4.30731023e+02, 4.49146075e+02, 4.67194055e+02,
    4.84813944e+02, 5.01944484e+02, 5.18524222e+02, 5.37149586e+02,
    5.55439419e+02, 5.73183222e+02, 5.90313890e+02, 6.06763383e+02,
    6.24734722e+02, 6.42913080e+02, 6.60475401e+02, 6.77380750e+02,
    6.93589165e+02, 7.10673664e+02, 7.28549019e+02, 7.45764836e+02,
    7.62287490e+02, 7.78084501e+02, 7.94067415e+02, 8.11388040e+02,
    8.28017065e+02, 8.43926807e+02, 8.59090657e+02, 8.73781719e+02,
    8.90271231e+02, 9.06042387e+02, 9.21072225e+02, 9.35338820e+02,
    9.48821290e+02, 9.63851976e+02, 9.78408393e+02, 9.92198695e+02,
    1.00520471e+03, 1.01740925e+03, 1.03034791e+03, 1.04321082e+03,
    1.05527354e+03, 1.06652095e+03, 1.07693884e+03, 1.08735524e+03,
    1.09786409e+03, 1.10752194e+03, 1.11631608e+03, 1.12423469e+03,
    1.13155259e+03, 1.13876042e+03, 1.14503915e+03, 1.15037793e+03,
    1.15476681e+03, 1.15825675e+03, 1.16159073e+03, 1.16341993e+03,
    1.16373627e+03, 1.16250108e+03, 1.15962334e+03, 1.15522895e+03,
    1.14959388e+03, 1.14271604e+03, 1.13458789e+03, 1.12520282e+03,
    1.11161062e+03, 1.09478450e+03, 1.07637684e+03, 1.05637893e+03,
    1.03478294e+03, 1.00650504e+03, 9.69160577e+02, 9.29522590e+02,
    8.87575432e+02, 8.43304428e+02, 7.79324316e+02, 6.43436215e+02,
    4.97800844e+02, 3.42177581e+02, 1.76363891e+02, 1.13452063e-04
])

dP_dr_ref = np.array([
    5.13604875e+03, 5.73767736e+03, 6.36505356e+03, 7.01430176e+03,
    7.68093623e+03, 8.35984657e+03, 9.08116831e+03, 9.82501778e+03,
    1.05788996e+04, 1.13381646e+04, 1.20977657e+04, 1.28939934e+04,
    1.37203962e+04, 1.45451147e+04, 1.53638410e+04, 1.61720560e+04,
    1.70018830e+04, 1.78833255e+04, 1.87532182e+04, 1.96077990e+04,
    2.04432199e+04, 2.12748213e+04, 2.21886224e+04, 2.30831814e+04,
    2.39553143e+04, 2.48018284e+04, 2.56195259e+04, 2.65440338e+04,
    2.74511357e+04, 2.83296061e+04, 2.91758837e+04, 2.99863605e+04,
    3.08790204e+04, 3.17837681e+04, 3.26566119e+04, 3.34953988e+04,
    3.42980336e+04, 3.51474434e+04, 3.60391876e+04, 3.68968278e+04,
    3.77185934e+04, 3.85027795e+04, 3.92974498e+04, 4.01633560e+04,
    4.09935425e+04, 4.17865512e+04, 4.25409876e+04, 4.32712636e+04,
    4.40971333e+04, 4.48859404e+04, 4.56364794e+04, 4.63476063e+04,
    4.70182396e+04, 4.77713828e+04, 4.85004086e+04, 4.91899408e+04,
    4.98390402e+04, 5.04468266e+04, 5.10943552e+04, 5.17389051e+04,
    5.23422731e+04, 5.29036908e+04, 5.34224444e+04, 5.39423596e+04,
    5.44684228e+04, 5.49507824e+04, 5.53888111e+04, 5.57819357e+04,
    5.61448746e+04, 5.65038536e+04, 5.68152579e+04, 5.70785795e+04,
    5.72933639e+04, 5.74627402e+04, 5.76321919e+04, 5.77240955e+04,
    5.77388907e+04, 5.76754066e+04, 5.75278531e+04, 5.72982919e+04,
    5.70049804e+04, 5.66488123e+04, 5.62295336e+04, 5.57469445e+04,
    5.50510470e+04, 5.41918544e+04, 5.32537645e+04, 5.22365784e+04,
    5.11401545e+04, 4.97069576e+04, 4.78178309e+04, 4.58173642e+04,
    4.37053669e+04, 4.14817196e+04, 3.82758781e+04, 3.14975302e+04,
    2.42818331e+04, 1.66271563e+04, 8.53571072e+03, 5.46760692e-03
])


# Sectional thrust and power contributions

dT = np.asarray(driver.get_dT())
dC = np.asarray(driver.get_dC())

Omega = 2100.0 * 2.0 * np.pi / 60.0

dP = Omega * dC


# Global performance

T = np.sum(dT)
P = np.sum(dP)
eta = T * 45.0 / P

print("\nNew BEMT results:")
print(f"Thrust: {T:.6f} N")
print(f"Power: {P:.6f} W")
print(f"Efficiency: {eta:.6f}")


# Radial distributions

dr = (R_tip - R_hub) / (n_elements - 1)

dT_dr = dT / dr
dP_dr = dP / dr

r_R = r / R_tip


# Interpolate reference distributions onto the new mesh

dT_dr_ref_interp = np.interp(r_R, r_R_ref, dT_dr_ref)
dP_dr_ref_interp = np.interp(r_R, r_R_ref, dP_dr_ref)


import matplotlib.pyplot as plt


# Thrust distribution

plt.figure(figsize=(8, 5))

plt.plot(r_R, dT_dr, linewidth=2, label="BEMT C++")
plt.plot(r_R_ref, dT_dr_ref, 'k--', linewidth=1.5, label="BEMT reference")

plt.xlabel("r/R")
plt.ylabel("dT/dr (N/m)")
plt.title("Thrust distribution")
plt.legend()
plt.grid(True)
plt.tight_layout()


# Power distribution

plt.figure(figsize=(8, 5))

plt.plot(r_R, dP_dr, linewidth=2, label="BEMT C++")
plt.plot(r_R_ref, dP_dr_ref, 'k--', linewidth=1.5, label="BEMT reference")

plt.xlabel("r/R")
plt.ylabel("dP/dr (W/m)")
plt.title("Power distribution")
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.show()




# Performance map plots

plt.figure(figsize=(8, 5))

for pitch in pycfg["performance_map"]["collective_pitch_vect"]:

    mask = np.isclose(pitch_map, pitch)

    J = J_map[mask]
    eta = eta_map[mask]

    idx = np.argsort(J)

    plt.plot(J[idx], eta[idx], linewidth=2,
             label=f"Pitch = {np.rad2deg(pitch):.0f} deg")

plt.xlabel("J")
plt.ylabel("Efficiency")
plt.title("Propeller efficiency")
plt.legend()
plt.grid(True)
plt.tight_layout()


# Thrust coefficient

plt.figure(figsize=(8, 5))

for pitch in pycfg["performance_map"]["collective_pitch_vect"]:

    mask = np.isclose(pitch_map, pitch)

    J = J_map[mask]
    CT = CT_map[mask]

    idx = np.argsort(J)

    plt.plot(J[idx], CT[idx], linewidth=2,
             label=f"Pitch = {np.rad2deg(pitch):.0f} deg")

plt.xlabel("J")
plt.ylabel("CT")
plt.title("Thrust coefficient")
plt.legend()
plt.grid(True)
plt.tight_layout()


# Power coefficient

plt.figure(figsize=(8, 5))

for pitch in pycfg["performance_map"]["collective_pitch_vect"]:

    mask = np.isclose(pitch_map, pitch)

    J = J_map[mask]
    CP = CP_map[mask]

    idx = np.argsort(J)

    plt.plot(J[idx], CP[idx], linewidth=2,
             label=f"Pitch = {np.rad2deg(pitch):.0f} deg")

plt.xlabel("J")
plt.ylabel("CP")
plt.title("Power coefficient")
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.show()