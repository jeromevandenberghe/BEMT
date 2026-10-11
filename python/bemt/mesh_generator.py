import numpy as np
from scipy.interpolate import interp1d

def generate_bemt_mesh(radius_vect, chords_vect, twists_vect, n_elements=50, spacing='linear'):
    chords_interp = interp1d(radius_vect, chords_vect, kind='cubic')
    twists_interp = interp1d(radius_vect, twists_vect, kind='cubic')
    if spacing == 'linear':
        radius_vect_mesh = np.linspace(radius_vect[0], radius_vect[-1], n_elements) # assumption: element = station
        chords_vect_mesh = chords_interp(radius_vect_mesh)
        twists_vect_mesh = twists_interp(radius_vect_mesh)
    else:
        raise ValueError(f"Unknown spacing method: {spacing}")

    return radius_vect_mesh, chords_vect_mesh, twists_vect_mesh



