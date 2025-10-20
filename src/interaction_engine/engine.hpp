#ifndef QVSE_INTERACTION_ENGINE_HPP
#define QVSE_INTERACTION_ENGINE_HPP

#include <vector>
#include <random>
#include <utility>

namespace qvse {

/**
 * @class InteractionEngine
 * @brief Simulates the dynamics of a two-level atom coupled to the vacuum field.
 *
 * This class implements a Monte Carlo simulation to solve the Abraham-Lorentz-Langevin
 * equation for a classical electron bound in a simple harmonic potential. It uses the
 * Velocity Verlet integrator for numerical stability and OpenMP for parallelization of
 * Monte Carlo cycles. The primary output is the average lifetime of the excited state,
 * which is used to calculate the Einstein A coefficient.
 */
class InteractionEngine {
public:
    /**
     * @brief Constructs the interaction engine for a specific atomic transition.
     * @param delta_E The energy difference between the two atomic levels, in electron-volts (eV).
     */
    explicit InteractionEngine(double delta_E);

    /**
     * @brief Runs the Monte Carlo simulation to determine the spontaneous emission rate.
     * @param spectral_density The spectral energy density of the vacuum field.
     * @param num_cycles The total number of Monte Carlo trajectories to simulate.
     * @param dt The timestep for the numerical integration, in seconds.
     * @return The calculated Einstein A coefficient (s^-1).
     */
    double run_simulation(const std::vector<std::pair<double, double>>& spectral_density, int num_cycles, double dt);

private:
    // Represents the state of the classical electron oscillator.
    struct AtomState {
        double x; // position
        double v; // velocity
        double a; // acceleration
    };

    // Parameters of the simulation derived from delta_E.
    double omega0;      // Natural frequency of the oscillator (rad/s)
    double initial_energy; // Initial energy of the excited state (Joules)
    double ground_state_energy_threshold; // Energy threshold for decay (Joules)

    // Random number generation for the stochastic force.
    std::mt19937 random_generator;

    /**
     * @brief Executes a single simulation trajectory until the atom decays.
     * @param spectral_density The spectral energy density of the vacuum field.
     * @param dt The integration timestep (s).
     * @return The lifetime of the excited state for this single trajectory (s).
     */
    double single_trajectory(const std::vector<std::pair<double, double>>& spectral_density, double dt);

    /**
     * @brief Calculates the total force on the electron at a given state.
     * @param state The current state of the atom (position, velocity).
     * @param spectral_density The spectral energy density of the vacuum field.
     * @param dt The integration timestep, required for some force calculations.
     * @return The total force in Newtons.
     */
    double calculate_total_force(const AtomState& state, const std::vector<std::pair<double, double>>& spectral_density, double dt);

    /**
     * @brief Calculates the stochastic force based on the vacuum field spectral density.
     * @param spectral_density The spectral energy density of the vacuum field.
     * @param dt The integration timestep.
     * @param gamma The radiation damping coefficient.
     * @return A random force value for the current timestep.
     */
    double get_stochastic_force(const std::vector<std::pair<double, double>>& spectral_density, double dt, double gamma);
};

} // namespace qvse

#endif // QVSE_INTERACTION_ENGINE_HPP
