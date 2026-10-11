"""Test BEMT Python/C++ interface."""

import bemt


def polar_interpolator(Re, alpha):

    cl = 0.1 * alpha
    cd = 0.01 + 0.001 * alpha**2

    return cl, cd


driver = bemt.Driver(polar_interpolator)

driver.run()