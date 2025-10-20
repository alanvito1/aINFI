#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/stl.h>
#include "engine.hpp"
#include <vector>
#include <utility>

namespace py = pybind11;

/**
 * @brief Python wrapper function to run the QVSE interaction simulation.
 *
 * This function creates an instance of the InteractionEngine, runs the simulation,
 * and returns the result. It provides a clean interface between the C++ core
 * and the Python environment.
 *
 * @param spectral_density A NumPy array of shape (N, 2) representing the spectral
 *                         density, where column 0 is frequency (rad/s) and
 *                         column 1 is energy density (J*s/m^3).
 * @param delta_E The energy difference for the atomic transition in eV.
 * @param num_cycles The number of Monte Carlo trajectories to simulate.
 * @param dt The timestep for the numerical integration in seconds.
 * @return The calculated Einstein A coefficient (s^-1), representing the
 *         spontaneous emission rate.
 */
double run_qvse_simulation(py::array_t<double> spectral_density, double delta_E, int num_cycles, double dt) {
    // Request a buffer descriptor from the NumPy array
    py::buffer_info buf = spectral_density.request();
    if (buf.ndim != 2 || buf.shape[1] != 2) {
        throw std::runtime_error("NumPy array must be of shape (N, 2)");
    }

    // Convert the NumPy array to std::vector<std::pair<double, double>>
    std::vector<std::pair<double, double>> spectral_density_vec;
    spectral_density_vec.reserve(buf.shape[0]);
    double* ptr = static_cast<double*>(buf.ptr);
    for (ssize_t i = 0; i < buf.shape[0]; ++i) {
        spectral_density_vec.emplace_back(ptr[i * 2], ptr[i * 2 + 1]);
    }

    // Instantiate the engine with the specific atomic energy level
    qvse::InteractionEngine engine(delta_E);

    // Execute the simulation and return the result
    return engine.run_simulation(spectral_density_vec, num_cycles, dt);
}

// Module definition using Pybind11
PYBIND11_MODULE(interaction_engine, m) {
    m.doc() = "Python bindings for the QVSE Interaction Engine";

    m.def("run_simulation", &run_qvse_simulation,
          "Runs the full atom-vacuum interaction simulation",
          py::arg("spectral_density"),
          py::arg("delta_e"),
          py::arg("num_cycles"),
          py::arg("dt"));
}
