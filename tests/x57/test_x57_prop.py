"""X-57 high-lift propeller test (Sheridan et al., 2021).

The MH114 polar files are provided in Polars/. 
"""

from pathlib import Path
import bemt
import numpy as np
from load_polars import load_polars

thisdir = Path(__file__).resolve().parent

# X-57 high-lift propeller geometry.
n_blades = 5
R_tip = 0.576 / 2.0
R_hub = 0.1168 / 2.0
n_elements = 200
collective_pitch = 0.0

blade_data = np.loadtxt(thisdir / "Geometry" / "blade_geometry.txt", skiprows=1)
radius_vect = blade_data[:, 0] * R_tip
chords_vect = blade_data[:, 1]
twists_vect = np.deg2rad(blade_data[:, 2])
r, chord, twist = bemt.generate_bemt_mesh(radius_vect, chords_vect, twists_vect, n_elements=n_elements)

Re_vect, aoa_vect, cl_matrix, cd_matrix = load_polars(thisdir / "Polars")

# Propeller operating condition.
vinf = 29.838
omega = 4550.0 * 2.0 * np.pi / 60.0
alpha = 0.0  # degrees

pycfg = {
    "geometry": {
        "radius_vect": r.tolist(), "chords_vect": chord.tolist(), "twists_vect": twist.tolist(),
        "radius_hub": R_hub, "radius_tip": R_tip, "collective_pitch": collective_pitch,
        "n_elements": n_elements, "n_blades": n_blades, "airfoil_thickness_ratio": 0.1302,
    },
    "performance_map": {
        "vinf_vect": [vinf], "Omega_vect": [omega],
        "collective_pitch_vect": [collective_pitch], "altitude_vect": [0.0],
    },
    "wake": {"method": "ConwayBemt"},
    "polars": {
        "Re_vect": Re_vect.tolist(), "alpha_vect": aoa_vect.tolist(),
        "cl_matrix": cl_matrix.tolist(), "cd_matrix": cd_matrix.tolist(),
    },
    "freestream": {"vinf": vinf, "altitude": 0.0, "Omega": omega, "aoa": np.deg2rad(alpha)},
    "solver": {"max_iter": 1000, "tol": 1e-6},
}

# Run BEMT.
cfg = bemt.parse_config(pycfg)
driver = bemt.Driver(cfg)
driver.run()

print("AoA =", alpha, "deg")
print("Thrust =", driver.get_thrust(), "N")
print("Power =", driver.get_power(), "W")

# Evaluate induced axial, radial, and tangential velocity fields.
nx, nr = 150, 100
x_vect = np.linspace(-R_tip, 5.0 * R_tip, nx)
r_vect = np.linspace(0.0, 1.5 * R_tip, nr)
X, R = np.meshgrid(x_vect, r_vect)
coordinates = np.column_stack((X.ravel(), R.ravel(), np.zeros(X.size)))

wake = driver.compute_wake(coordinates.ravel().tolist())
va = np.asarray(wake.get_axial_velocity()).reshape(X.shape)
vr = np.asarray(wake.get_radial_velocity()).reshape(X.shape)
vu = np.asarray(wake.get_tangential_velocity()).reshape(X.shape)

