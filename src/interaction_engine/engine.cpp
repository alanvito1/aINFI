#include "engine.hpp"
#include "../common/constants.hpp"
#include <cmath>
#include <stdexcept>
#include <omp.h>
#include <limits>

namespace qvse {

namespace c = qvse::constants;

InteractionEngine::InteractionEngine(double delta_E) {
    if (delta_E <= 0) {
        throw std::invalid_argument("Energy difference (delta_E) must be positive.");
    }

    const double delta_E_joules = delta_E * c::E;
    omega0 = delta_E_joules / c::HBAR_JS;
    initial_energy = delta_E_joules;

    const double ground_state_energy = c::HBAR_JS * omega0 / 2.0;
    ground_state_energy_threshold = ground_state_energy * 1.1;

    std::random_device rd;
    random_generator.seed(rd());
}

double InteractionEngine::run_simulation(const std::vector<std::pair<double, double>>& spectral_density, int num_cycles, double dt) {
    if (num_cycles <= 0) {
        throw std::invalid_argument("Number of cycles must be positive.");
    }
    if (dt <= 0) {
        throw std::invalid_argument("Timestep (dt) must be positive.");
    }

    double total_lifetime = 0.0;
    #pragma omp parallel for reduction(+:total_lifetime)
    for (int i = 0; i < num_cycles; ++i) {
        total_lifetime += single_trajectory(spectral_density, dt);
    }

    const double average_lifetime = total_lifetime / num_cycles;
    return 1.0 / average_lifetime;
}

double InteractionEngine::single_trajectory(const std::vector<std::pair<double, double>>& spectral_density, double dt) {
    const double initial_amplitude = std::sqrt(2.0 * initial_energy / (c::ELECTRON_MASS * omega0 * omega0));
    AtomState state = {initial_amplitude, 0.0, 0.0};
    state.a = calculate_total_force(state, spectral_density, dt) / c::ELECTRON_MASS;
    double time = 0.0;

    while (true) {
        state.v += state.a * 0.5 * dt;
        state.x += state.v * dt;
        const double force = calculate_total_force(state, spectral_density, dt);
        state.a = force / c::ELECTRON_MASS;
        state.v += state.a * 0.5 * dt;
        time += dt;

        const double kinetic_energy = 0.5 * c::ELECTRON_MASS * state.v * state.v;
        const double potential_energy = 0.5 * c::ELECTRON_MASS * omega0 * omega0 * state.x * state.x;
        const double total_energy = kinetic_energy + potential_energy;

        if (total_energy < ground_state_energy_threshold) {
            break;
        }
    }
    return time;
}

double InteractionEngine::calculate_total_force(const AtomState& state, const std::vector<std::pair<double, double>>& spectral_density, double dt) {
    const double f_bind = -c::ELECTRON_MASS * omega0 * omega0 * state.x;
    const double gamma = (c::E * c::E * omega0 * omega0) / (6.0 * M_PI * c::EPSILON_0 * std::pow(c::C, 3));
    const double f_rad = -gamma * state.v;
    const double f_stoc = get_stochastic_force(spectral_density, dt, gamma);
    return f_bind + f_rad + f_stoc;
}

double InteractionEngine::get_stochastic_force(const std::vector<std::pair<double, double>>& spectral_density, double dt, double gamma) {
    double rho_omega0 = 0.0;
    double min_freq_diff = std::numeric_limits<double>::max();
    if (spectral_density.empty()) {
        throw std::runtime_error("Spectral density data cannot be empty.");
    }
    for (const auto& point : spectral_density) {
        double freq_diff = std::abs(point.first - omega0);
        if (freq_diff < min_freq_diff) {
            min_freq_diff = freq_diff;
            rho_omega0 = point.second;
        }
    }

    // Fluctuation-Dissipation Theorem: D = gamma * k_B * T_eff
    // For vacuum fluctuations, the effective energy is related to the spectral density.
    // D = gamma * (pi * c / omega_0^2) * rho(omega_0)
    const double diffusion_coeff = gamma * (M_PI * c::C / (omega0 * omega0)) * rho_omega0;
    const double variance = 2.0 * diffusion_coeff * dt;
    const double std_dev = std::sqrt(variance);

    std::normal_distribution<double> distribution(0.0, std_dev);
    return distribution(random_generator);
}

} // namespace qvse
