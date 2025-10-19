#ifndef CASIMIR_SOLVER_H
#define CASIMIR_SOLVER_H

#include <string>

/**
 * @brief Calculates the Casimir force per unit area between two parallel conductive plates.
 *
 * This function implements a direct mode summation method to calculate the Casimir force.
 * It takes the distance between the plates as input and returns the force per unit area.
 * The formula used is F_c/A = -ħcπ^2 / 240a^4, where 'a' is the distance.
 *
 * @param a The distance between the plates in meters.
 * @return The Casimir force per unit area in N/m^2.
 */
double calculate_casimir_force(double a);

#endif // CASIMIR_SOLVER_H
