import numpy as np
from scipy.interpolate import interp1d


def generate_bemt_mesh(radius_vect, chords_vect, twists_vect, n_elements=50, spacing='linear'):

    chords_interp = interp1d(radius_vect, chords_vect, kind='linear')
    twists_interp = interp1d(radius_vect, twists_vect, kind='linear')

    if spacing == 'linear':

        dr = (radius_vect[-1] - radius_vect[0]) / n_elements

        radius_vect_mesh = radius_vect[0] + (np.arange(n_elements) + 0.5) * dr

        chords_vect_mesh = chords_interp(radius_vect_mesh)
        twists_vect_mesh = twists_interp(radius_vect_mesh)

    else:
        raise ValueError(f"Unknown spacing method: {spacing}")

    return radius_vect_mesh, chords_vect_mesh, twists_vect_mesh