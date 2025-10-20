import pytest
import numpy as np
import math
import sys
import os

# Add the project root to the Python path to ensure the compiled C++ module can be found.
# This makes the test runnable from different directories.
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '../..')))

try:
    import interaction_engine
    from src.common import constants
except ImportError:
    pytest.skip("Skipping C++ extension tests: module not compiled.", allow_module_level=True)


def generate_free_vacuum_spectral_density(omega_range, num_points=1000):
    """
    Generates the theoretical spectral energy density for a free vacuum.

    Formula: ρ(ω) = (ħ * ω^3) / (2 * π^2 * c^3)

    Args:
        omega_range (tuple): A tuple (omega_min, omega_max) specifying the frequency
                             range in rad/s.
        num_points (int): The number of points to generate in the range.

    Returns:
        np.ndarray: A NumPy array of shape (num_points, 2) where column 0 is
                    frequency (ω) and column 1 is spectral density (ρ(ω)).
    """
    omegas = np.linspace(omega_range[0], omega_range[1], num_points)

    numerator = constants.HBAR_JS * omegas**3
    denominator = 2 * math.pi**2 * constants.C**3
    rho = numerator / denominator

    return np.column_stack((omegas, rho))


def test_spontaneous_emission_rate_matches_theory():
    """
    Validates that the simulated spontaneous emission rate (Einstein A coefficient)
    for a mock two-level atom matches the known theoretical value from classical
    electrodynamics with less than 5% divergence.
    """
    # 1. Define simulation parameters for the Hydrogen Lyman-alpha transition.
    delta_e_ev = 10.2  # Energy difference in electron-volts (eV).
    # NOTE: The full 5000 cycles are intended for the CI/CD pipeline.
    # This test may time out in interactive environments due to its computational cost.
    num_cycles = 5000  # Number of Monte Carlo trajectories for statistical accuracy.

    # 2. Calculate the theoretical Einstein A coefficient (classical decay rate).
    # This serves as the ground truth for our validation.
    delta_e_joules = delta_e_ev * constants.E
    omega0 = delta_e_joules / constants.HBAR_JS  # Natural frequency of the oscillator.

    numerator = (constants.E**2) * (omega0**2)
    denominator = (6 * math.pi * constants.EPSILON_0 * constants.ELECTRON_MASS * (constants.C**3))
    a_theory = numerator / denominator

    # 3. Choose a stable timestep for the simulation. A small fraction of the
    #    oscillation period is a robust choice for the Velocity Verlet integrator.
    period = 2 * math.pi / omega0
    dt = period / 100.0  # Use 100 steps per classical oscillation period.

    # 4. Generate the free vacuum spectral density over a relevant range.
    # The range should comfortably bracket the natural frequency omega0.
    omega_range = (omega0 * 0.1, omega0 * 10)
    spectral_density = generate_free_vacuum_spectral_density(omega_range)

    # 5. Run the C++ simulation via the Pybind11 wrapper.
    a_simulated = interaction_engine.run_simulation(
        spectral_density=spectral_density,
        delta_e=delta_e_ev,
        num_cycles=num_cycles,
        dt=dt
    )

    # 5. Validate the simulation result against the theoretical value.
    divergence = abs(a_simulated - a_theory) / a_theory

    print(f"\n--- Validation Results ---")
    print(f"Theoretical Einstein A: {a_theory:.4e} s^-1")
    print(f"Simulated Einstein A:   {a_simulated:.4e} s^-1")
    print(f"Divergence:             {divergence:.2%}")
    print(f"--------------------------")

    # Acceptance Criterion: The divergence must be less than 5%.
    assert divergence < 0.05, f"Divergence ({divergence:.2%}) exceeds the 5% threshold."
