"""
Read the airfoil polars from text files and prepare them for the BEMT solver.
"""

import numpy as np
import os


def load_polars(polars_dir):

    # Reynolds numbers
    Re_vect = np.loadtxt(os.path.join(polars_dir, "reynolds.txt"))

    cl_matrix = []
    cd_matrix = []

    for Re in Re_vect:

        # Read the polar corresponding to the Reynolds number
        file_name = os.path.join(polars_dir, f"mh114_Re_{round(Re)}.txt")
        data = np.loadtxt(file_name)

        # The columns contain alpha (deg), Cl and Cd
        aoa_vect = data[:, 0]
        cl_matrix.append(data[:, 1])
        cd_matrix.append(data[:, 2])

    # Convert the data to numpy arrays
    cl_matrix = np.array(cl_matrix)
    cd_matrix = np.array(cd_matrix)

    # Convert angles to radians
    aoa_vect = np.deg2rad(aoa_vect)

    return Re_vect, aoa_vect, cl_matrix.ravel(), cd_matrix.ravel()