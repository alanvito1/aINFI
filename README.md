# Quantum Vacuum Simulation Environment (QVSE)

## 1. Introduction

The Quantum Vacuum Simulation Environment (QVSE) is a computational physics project designed to theoretically validate the feasibility of net energy gain from atom-vacuum interaction in a quantum non-equilibrium regime. The project's mission is to build a high-fidelity simulation environment to explore this specific and promising theoretical pathway.

## 2. Core Principles

The project is guided by a set of fundamental principles to ensure the integrity and quality of the research:

*   **Scientific Rigor Above All:** All simulation logic is directly traceable to established physical principles.
*   **Reproducibility by Design:** The environment is architected to ensure that all simulation results are deterministically reproducible.
*   **Modularity and Independent Validation:** The software is composed of independent, cohesive modules that can be tested and validated in isolation.
*   **Transparency and Peer Review:** All core source code is subject to a mandatory internal peer review process.

## 3. Architecture Overview

QVSE employs a hybrid C++/Python architecture to leverage the strengths of both languages. High-performance numerical solvers are written in C++20 for maximum speed, while Python 3.12 is used for orchestration, data analysis, and high-level control.

The system is composed of three core modules:

*   **`atom_state_solver` (Python):** A Python module that calculates the discrete energy levels of an atom (e.g., hydrogen) using the Rydberg formula. This provides the initial state for the simulation.
*   **`vacuum_modeler` (C++):** A C++ extension responsible for modeling the quantum vacuum. It can calculate the Casimir force and generate the spectral energy density of the vacuum field.
*   **`interaction_engine` (C++):** The core of the simulation. This C++ extension simulates the interaction between the atom and the vacuum field using a Monte Carlo approach based on the Abraham-Lorentz-Langevin stochastic differential equation.

## 4. Getting Started

### Prerequisites

*   A C++20 compatible compiler (e.g., GCC, Clang) with OpenMP support.
*   Python 3.12 and development headers.
*   `git`.

### Installation and Build

1.  **Clone the repository:**
    ```bash
    git clone <repository-url>
    cd qvse-simulation # Or your repository's directory name
    ```

2.  **Install Python dependencies:**
    The project requires the following Python packages:
    *   `pybind11`
    *   `setuptools`
    *   `numpy`
    *   `pytest` (for running tests)

    You can install them using pip:
    ```bash
    pip install pybind11 setuptools numpy pytest
    ```

3.  **Build the C++ extensions:**
    The C++ modules are compiled into Python extensions using `setuptools`. Run the following command from the root of the repository:
    ```bash
    python setup.py build_ext --inplace
    ```
    This will place the compiled `.so` (or `.pyd` on Windows) files in the root directory, making them importable by Python scripts.

### Running Tests

To verify that the installation and build were successful, run the test suite using `pytest`.

```bash
# Add the project root to the PYTHONPATH to ensure modules are found
export PYTHONPATH=$PYTHONPATH:.

# Run the tests
pytest
```

## 5. Usage Example

The following example demonstrates how to orchestrate a simple simulation run to calculate the spontaneous emission rate (Einstein A coefficient) for a hydrogen atom's Lyman-alpha transition.

```python
import numpy as np
from src.atom_state_solver.solver import calculate_energy_levels
from vacuum_modeler import get_spectral_density
from interaction_engine import run_simulation

def main():
    # 1. Define the atomic transition
    # Calculate the energy difference for the Hydrogen Lyman-alpha transition (n=2 to n=1)
    energy_levels = calculate_energy_levels(n_levels=2)
    delta_e = energy_levels[1] - energy_levels[0]
    print(f"Energy difference (Lyman-alpha): {delta_e:.2f} eV")

    # 2. Get the spectral density of the vacuum
    # This function returns a plausible spectral density for testing purposes.
    # The array is of shape (N, 2) with [frequency (rad/s), energy_density (J*s/m^3)]
    spectral_density = get_spectral_density(plate_distance_nm=100)

    # 3. Run the interaction simulation
    num_cycles = 1000  # Number of Monte Carlo trajectories for statistical accuracy
    dt = 1e-18         # Timestep for numerical integration (seconds)

    decay_rate = run_simulation(
        spectral_density=spectral_density,
        delta_e=delta_e,
        num_cycles=num_cycles,
        dt=dt
    )

    print(f"Calculated Decay Rate (Einstein A coefficient): {decay_rate:.4e} s^-1")


if __name__ == "__main__":
    main()
```
*Note: The `get_spectral_density` function currently provides a mock implementation for testing the interaction engine. The full cavity QED model is under development.*
