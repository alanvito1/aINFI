import pytest
import vacuum_modeler
import numpy as np
import math

# --- Physical Constants for Verification ---
H_BAR = 1.054571817e-34  # J·s
C = 299792458.0         # m/s
PI = math.pi

def analytical_casimir_force(a):
    """
    Analytical formula for the Casimir force per unit area.
    """
    if a <= 0:
        return 0
    return - (H_BAR * C * PI**2) / (240 * a**4)

# Test cases: 10 points on a logarithmic scale from 10nm to 1000nm
# Distances in meters
test_distances = np.logspace(start=math.log10(10e-9), stop=math.log10(1000e-9), num=10)

@pytest.mark.parametrize("distance", test_distances)
def test_casimir_force_precision(distance):
    """
    Tests the C++ solver's precision against the analytical formula.
    """
    # Act
    simulated_force = vacuum_modeler.calculate_casimir_force(distance)

    # Assert
    theoretical_force = analytical_casimir_force(distance)

    # Calculate relative error, handle the case where theoretical_force is zero
    if theoretical_force == 0:
        assert simulated_force == 0, "Simulated force should be zero if theoretical is zero"
    else:
        relative_error = abs((simulated_force - theoretical_force) / theoretical_force)
        # Check if the divergence is less than 0.1%
        assert relative_error < 0.001, f"Precision test failed for distance {distance}m. Relative error: {relative_error * 100:.4f}%"

def test_invalid_distance():
    """
    Tests that the solver raises an appropriate error for invalid input (a <= 0).
    """
    with pytest.raises(ValueError):
        vacuum_modeler.calculate_casimir_force(0)
    with pytest.raises(ValueError):
        vacuum_modeler.calculate_casimir_force(-1e-9)
