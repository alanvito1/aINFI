#include "engine.hpp"
#include "../common/constants.hpp"
#include <cmath>
#include <stdexcept>
#include <omp.h>

namespace qvse {

namespace c = qvse::constants;

InteractionEngine::InteractionEngine(double delta_E) {
    if (delta_E <= 0) {
        throw std::invalid_argument("Energy difference (delta_E) must be positive.");
    }

    // Convert energy from eV to Joules for internal calculations
    const double delta_E_joules = delta_E * c::E;

    // Calculate the natural frequency of the two-level atom model
    omega0 = delta_E_joules / c::HBAR_JS;

    // The initial energy of the oscillator is the transition energy
    initial_energy = delta_E_joules;

    // Set the decay threshold slightly above zero to ensure the simulation terminates
    ground_state_energy_threshold = initial_energy / 1000.0; // A small fraction of initial energy

    // Seed the random number generator for stochastic force calculations
    std::random_device rd;
    random_generator.seed(rd());
}

double InteractionEngine::run_simulation(int num_cycles, double dt) {
    if (num_cycles <= 0) {
        throw std::invalid_argument("Number of cycles must be positive.");
    }
    if (dt <= 0) {
        throw std::invalid_argument("Timestep (dt) must be positive.");
    }

    double total_lifetime = 0.0;

    #pragma omp parallel for reduction(+:total_lifetime)
    for (int i = 0; i < num_cycles; ++i) {
        total_lifetime += single_trajectory(dt);
    }

    const double average_lifetime = total_lifetime / num_cycles;

    // The Einstein A coefficient is the inverse of the average lifetime
    return 1.0 / average_lifetime;
}

double InteractionEngine::single_trajectory(double dt) {
    // Initial condition: electron at maximum displacement, zero velocity
    // E = 0.5 * m * v^2 + 0.5 * m * omega0^2 * x^2
    // For v=0, x0 = sqrt(2 * E / (m * omega0^2))
    const double initial_amplitude = std::sqrt(2.0 * initial_energy / (c::ELECTRON_MASS * omega0 * omega0));

    AtomState state = {initial_amplitude, 0.0, 0.0};

    // Pre-calculate the first acceleration
    state.a = calculate_total_force(state, dt) / c::ELECTRON_MASS;

    double time = 0.0;

    while (true) {
        // Velocity Verlet Integrator
        // 1. Update velocity to half-step
        state.v += state.a * 0.5 * dt;

        // 2. Update position
        state.x += state.v * dt;

        // 3. Calculate force and acceleration at the new position
        const double force = calculate_total_force(state, dt);
        state.a = force / c::ELECTRON_MASS;

        // 4. Update velocity to full-step
        state.v += state.a * 0.5 * dt;

        time += dt;

        // Check for decay condition
        const double kinetic_energy = 0.5 * c::ELECTRON_MASS * state.v * state.v;
        const double potential_energy = 0.5 * c::ELECTRON_MASS * omega0 * omega0 * state.x * state.x;
        const double total_energy = kinetic_energy + potential_energy;

        if (total_energy < ground_state_energy_threshold) {
            break;
        }
    }
    return time;
}

double InteractionEngine::calculate_total_force(const AtomState& state, double dt) {
    // 1. Binding Force (Simple Harmonic Oscillator)
    const double f_bind = -c::ELECTRON_MASS * omega0 * omega0 * state.x;

    // 2. Radiation Reaction Force (Landau-Lifshitz approximation)
    // F_rad = -(e^2 * omega0^2 / (6*pi*eps0*c^3)) * v
    const double gamma = (c::E * c::E * omega0 * omega0) / (6.0 * M_PI * c::EPSILON_0 * std::pow(c::C, 3));
    const double f_rad = -gamma * state.v;

    // 3. Stochastic Force (Fluctuation-Dissipation Theorem)
    const double f_stoc = get_stochastic_force(dt);

    return f_bind + f_rad + f_stoc;
}

double InteractionEngine::get_stochastic_force(double dt) {
    // The variance of the stochastic force is derived from the power spectrum
    // of the vacuum field fluctuations.
    // Variance = (e^2 * hbar * omega0^3) / (3 * pi * eps0 * c^3) * dt
    const double variance = (c::E * c::E * c::HBAR_JS * std::pow(omega0, 3)) / (3.0 * M_PI * c::EPSILON_0 * std::pow(c::C, 3));

    // The standard deviation is the square root of the variance, scaled by 1/sqrt(dt)
    // because we are modeling a continuous process with discrete time steps.
    const double std_dev = std::sqrt(variance / dt);

    std::normal_distribution<double> distribution(0.0, std_dev);
    return distribution(random_generator);
}

} // namespace qvse
