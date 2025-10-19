"""
Unit tests for the Atom State Solver.

This test suite validates the accuracy of the energy level calculations against
theoretical values and ensures the solver's input validation is robust.
"""

import pytest
import numpy as np

from src.atom_state_solver.solver import calculate_energy_levels
from src.common.constants import RYDBERG_EV

def test_calculate_energy_levels_accuracy():
    """
    Validates the solver's output against the theoretical Rydberg formula.

    The test ensures that the calculated energy levels for the first 10 levels
    of a hydrogen atom are within the required 0.1% tolerance of the expected
    values.
    """
    n_levels = 10

    # Calculate the expected values based on the Rydberg formula
    # E_n = -E_0 / n^2
    n_values = np.arange(1, n_levels + 1)
    expected_energies = np.sort(-RYDBERG_EV / (n_values**2))

    # Get the results from the solver
    calculated_energies = calculate_energy_levels(n_levels=n_levels)

    # Compare the results with a relative tolerance of 0.1% (1e-3)
    np.testing.assert_allclose(
        calculated_energies,
        expected_energies,
        rtol=1e-3,
        err_msg="Calculated energy levels deviate from theoretical values by more than 0.1%."
    )

def test_invalid_n_levels_input_raises_value_error():
    """
    Ensures the solver raises a ValueError for invalid 'n_levels' inputs.

    The function must reject non-positive integers, as they are physically
    and mathematically meaningless in this context.
    """
    invalid_inputs = [0, -1, -10, 5.5, 'a']

    for invalid_input in invalid_inputs:
        with pytest.raises(ValueError) as excinfo:
            calculate_energy_levels(n_levels=invalid_input)

        assert f"must be a positive integer" in str(excinfo.value)
