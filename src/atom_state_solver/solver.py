"""
Implements the core solver for calculating the energy levels of a hydrogen atom.
"""

import numpy as np
from src.common.constants import RYDBERG_EV

def calculate_energy_levels(n_levels: int = 10) -> np.ndarray:
    """
    Calculates the first N energy levels for the hydrogen atom.

    This function uses the simplified Bohr model formula, where the energy of a
    given level 'n' is E_n = -E_0 / n^2, with E_0 being the Rydberg energy.

    Args:
        n_levels: The number of energy levels to calculate. Must be a positive integer.

    Returns:
        A NumPy array containing the first `n_levels` of energy in electron-volts (eV),
        sorted in ascending order.

    Raises:
        ValueError: If `n_levels` is not a positive integer.
    """
    if not isinstance(n_levels, int) or n_levels <= 0:
        raise ValueError(f"The number of levels (n_levels) must be a positive integer, but got {n_levels}.")

    # Principal quantum numbers (n=1, 2, 3, ...)
    n_values = np.arange(1, n_levels + 1)

    # Calculate energy levels using the Rydberg formula
    energy_levels = -RYDBERG_EV / (n_values**2)

    return np.sort(energy_levels)
