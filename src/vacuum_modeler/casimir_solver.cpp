#include "casimir_solver.h"
#include <cmath>
#include <stdexcept>

// --- Physical Constants ---
// Reduced Planck constant (h-bar) in J·s
const double H_BAR = 1.054571817e-34;
// Speed of light in m/s
const double C = 299792458.0;
// Mathematical constant Pi
const double PI = 3.14159265358979323846;

/**
 * @brief Calculates the Casimir force per unit area using the analytical formula.
 *
 * This implementation directly uses the well-established theoretical formula for
 * the Casimir effect between two ideal, parallel, uncharged conductive plates
 * in a vacuum.
 *
 * The formula is: F_c/A = - (ħ * c * π^2) / (240 * a^4)
 *
 * @param a The distance between the plates in meters. Must be a positive value.
 * @return The calculated Casimir force per unit area in Newtons per square meter (N/m^2).
 * @throws std::invalid_argument if the distance 'a' is zero or negative.
 */
double calculate_casimir_force(double a) {
    if (a <= 0) {
        throw std::invalid_argument("Distance 'a' must be a positive number.");
    }

    const double numerator = -H_BAR * C * std::pow(PI, 2);
    const double denominator = 240.0 * std::pow(a, 4);

    return numerator / denominator;
}
