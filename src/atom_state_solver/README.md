# Atom State Solver

## Overview

This module, `atom_state_solver`, is a core component of the Quantum Vacuum Simulation Environment (QVSE). It provides a validated numerical solver for calculating the discrete energy levels of a hydrogen atom. The accuracy of this solver is critical, as its output serves as the initial state (`E_in`) for subsequent simulations in the Interaction Engine.

## Scientific Approach

The solver implements the well-established Rydberg formula for hydrogen-like atoms, which is a direct analytical solution to the Schrödinger equation for this system. The energy `E` for a given principal quantum number `n` is calculated as:

```
E_n = -E_0 / n^2
```

Where `E_0` is the Rydberg energy, representing the ionization energy of the hydrogen atom.

## Implementation Details

- **Language:** Python 3.12
- **Core Libraries:**
    - `numpy`: For efficient numerical operations and data structures (specifically `np.ndarray`).
    - `qutip`: While the current implementation uses an analytical formula, standardizing on QuTiP's ecosystem is planned for future, more complex solvers.
- **Physical Constants:** The solver uses a high-precision value for the Rydberg constant, defined centrally at `src/common/constants.py` to ensure project-wide consistency.

## Usage

The primary function, `calculate_energy_levels`, returns a NumPy array of the first `N` energy levels in electron-volts (eV).

### Example

```python
import numpy as np
from src.atom_state_solver.solver import calculate_energy_levels

# Calculate the first 5 energy levels of the hydrogen atom
energy_levels = calculate_energy_levels(n_levels=5)

print("First 5 energy levels of Hydrogen (eV):")
print(energy_levels)
```
