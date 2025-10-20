#ifndef QVSE_CONSTANTS_HPP
#define QVSE_CONSTANTS_HPP

/**
 * @file constants.hpp
 * @brief Centralized physical constants for the QVSE C++ simulation engine.
 *
 * This file establishes a single source of truth for high-precision physical constants,
 * mirroring the values in src/common/constants.py. All values are sourced from
 * NIST CODATA 2018 (https://physics.nist.gov/cuu/pdf/wall_2018.pdf).
 */

namespace qvse {
namespace constants {

// Speed of Light in Vacuum (m/s)
constexpr double C = 299792458.0;

// Electron Mass (kg)
constexpr double ELECTRON_MASS = 9.1093837015e-31;

// Elementary Charge (Coulombs)
constexpr double E = 1.602176634e-19;

// Reduced Planck Constant (Joule-seconds)
constexpr double HBAR_JS = 1.054571817e-34;

// Reduced Planck Constant (eV-seconds)
constexpr double HBAR_EVS = 6.582119569e-16;

// Vacuum Electric Permittivity (F/m)
constexpr double EPSILON_0 = 8.8541878128e-12;

} // namespace constants
} // namespace qvse

#endif // QVSE_CONSTANTS_HPP
