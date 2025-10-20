"""
This module defines high-precision, centralized physical constants for the QVSE simulation.
Establishing a single source of truth for these values is critical for model accuracy and reproducibility.
"""

# Rydberg constant in electron-volts (eV)
# This value represents the ionization energy of the hydrogen atom in its ground state.
# Source: NIST CODATA 2018. (https://physics.nist.gov/cgi-bin/cuu/Value?rydhcev)
RYDBERG_EV = 13.605693122994


# --- NIST CODATA 2018 Values ---
# Source: https://physics.nist.gov/cuu/pdf/wall_2018.pdf

# Speed of Light in Vacuum (m/s)
C = 299792458.0

# Electron Mass (kg)
ELECTRON_MASS = 9.1093837015e-31

# Elementary Charge (Coulombs)
E = 1.602176634e-19

# Reduced Planck Constant (Joule-seconds)
HBAR_JS = 1.054571817e-34

# Reduced Planck Constant (eV-seconds)
# Converted for convenience in atomic-scale calculations.
HBAR_EVS = 6.582119569e-16

# Vacuum Electric Permittivity (F/m)
EPSILON_0 = 8.8541878128e-12
