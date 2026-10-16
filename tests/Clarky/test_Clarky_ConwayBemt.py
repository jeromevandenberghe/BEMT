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
        "n_elements": n_elements,
        "n_blades": n_blades,
    },

    "performance_map": {
    "vinf_vect": np.linspace(40.0, 200.0, 60).tolist(),
    "Omega_vect": [2100.0 * 2.0 * np.pi / 60.0],
    "collective_pitch_vect": np.deg2rad([0.0, 10.0, 20.0, 30.0]).tolist(),
    "altitude_vect": [0.0],
    },
    "wake": {
    "method": "ConwayBemt",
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

import matplotlib.pyplot as plt

# Wake evaluation grid

nx = 150
nr = 100

x_vect = np.linspace(-R_tip, 5.0 * R_tip, nx)
r_vect = np.linspace(0.0, 1.5 * R_tip, nr)

X, R = np.meshgrid(x_vect, r_vect)

coordinates = np.column_stack((
    X.ravel(),
    R.ravel(),
    np.zeros(X.size)
))

# Wake computation

wake = driver.compute_wake(coordinates.ravel().tolist())

va = np.asarray(wake.get_axial_velocity()).reshape(R.shape)
vr = np.asarray(wake.get_radial_velocity()).reshape(R.shape)
vu = np.asarray(wake.get_tangential_velocity()).reshape(R.shape)

# Axial velocity field

plt.figure(figsize=(10, 5))
plt.contourf(X / R_tip, R / R_tip, va, levels=50, cmap="jet")
plt.colorbar(label="Axial induced velocity (m/s)")
plt.axvline(0.0, color="k", linestyle="--")
plt.xlabel("x/R")
plt.ylabel("r/R")
plt.title("Conway - Axial velocity")
plt.tight_layout()

# Radial velocity field

plt.figure(figsize=(10, 5))
plt.contourf(X / R_tip, R / R_tip, vr, levels=50, cmap="jet")
plt.colorbar(label="Radial induced velocity (m/s)")
plt.axvline(0.0, color="k", linestyle="--")
plt.xlabel("x/R")
plt.ylabel("r/R")
plt.title("Conway - Radial velocity")
plt.tight_layout()

# Tangential velocity field

plt.figure(figsize=(10, 5))
plt.contourf(X / R_tip, R / R_tip, vu, levels=50, cmap="jet")
plt.colorbar(label="Tangential induced velocity (m/s)")
plt.axvline(0.0, color="k", linestyle="--")
plt.xlabel("x/R")
plt.ylabel("r/R")
plt.title("Bemt - Tangential velocity")
plt.tight_layout()

# Radial distributions at different downstream positions

x_sections = [0.0, 0.5, 1.0, 2.0, 5.0]

plt.figure(figsize=(8, 5))

for x_R in x_sections:
    idx = np.argmin(np.abs(x_vect / R_tip - x_R))
    plt.plot(r_vect / R_tip, va[:, idx], label=f"x/R = {x_R}")

plt.xlabel("r/R")
plt.ylabel("Axial induced velocity (m/s)")
plt.title("Conway - Axial velocity distributions")
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.figure(figsize=(8, 5))

for x_R in x_sections:
    idx = np.argmin(np.abs(x_vect / R_tip - x_R))
    plt.plot(r_vect / R_tip, vr[:, idx], label=f"x/R = {x_R}")

plt.xlabel("r/R")
plt.ylabel("Radial induced velocity (m/s)")
plt.title("Conway - Radial velocity distributions")
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.figure(figsize=(8, 5))

for x_R in x_sections:
    idx = np.argmin(np.abs(x_vect / R_tip - x_R))
    plt.plot(r_vect / R_tip, vu[:, idx], label=f"x/R = {x_R}")

plt.xlabel("r/R")
plt.ylabel("Tangential induced velocity (m/s)")
plt.title("Bemt - Tangential velocity distributions")
plt.legend()
plt.grid(True)
plt.tight_layout()



#####################################################################################################################################

# BEMT torque verification

rho = 1.225
vinf = pycfg["freestream"]["vinf"]

dC = np.asarray(driver.get_dC())
C_bemt = np.sum(dC)

r_check = np.asarray(r)

va3 = np.asarray(driver.get_va3())
va2 = 0.5 * (vinf + va3)

coordinates_check = np.column_stack((
    np.zeros(len(r_check)),
    r_check,
    np.zeros(len(r_check))
))

wake_check = driver.compute_wake(
    coordinates_check.ravel().tolist()
)

vu2plus = np.asarray(wake_check.get_tangential_velocity())

dC_dr = 2.0 * np.pi * rho * r_check**2 * va2 * vu2plus

C_reconstructed = np.trapezoid(dC_dr, r_check)

error = abs(C_reconstructed - C_bemt)
relative_error = error / abs(C_bemt) * 100.0

print("\nBEMT torque verification:")
print(f"BEMT torque: {C_bemt:.6f} Nm")
print(f"Reconstructed torque: {C_reconstructed:.6f} Nm")
print(f"Absolute error: {error:.6e} Nm")
print(f"Relative error: {relative_error:.6f} %")



# Torque distribution

dr = (R_tip - R_hub) / (n_elements - 1)

dC_dr_bemt = dC / dr

plt.figure(figsize=(8, 5))

plt.plot(r_check / R_tip, dC_dr_bemt,
         label="BEMT torque distribution")

plt.plot(r_check / R_tip, dC_dr, "--",
         label="Reconstructed from swirl")

plt.xlabel("r/R")
plt.ylabel("dC/dr (Nm/m)")
plt.title("BEMT - Torque consistency")
plt.legend()
plt.grid(True)
plt.tight_layout()


####################################################################################################################################

plt.show()