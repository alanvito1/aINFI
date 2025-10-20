#include <pybind11/pybind11.h>
#include "engine.hpp"

namespace py = pybind11;

/**
 * @brief Python wrapper function to run the QVSE interaction simulation.
 *
 * This function creates an instance of the InteractionEngine, runs the simulation,
 * and returns the result. It provides a clean interface between the C++ core
 * and the Python environment.
 *
 * @param delta_E The energy difference for the atomic transition in eV.
 * @param num_cycles The number of Monte Carlo trajectories to simulate.
 * @param dt The timestep for the numerical integration in seconds.
 * @return The calculated Einstein A coefficient (s^-1), representing the
 *         spontaneous emission rate.
 */
double run_qvse_simulation(double delta_E, int num_cycles, double dt) {
    // Instantiate the engine with the specific atomic energy level
    qvse::InteractionEngine engine(delta_E);

    // Execute the simulation and return the result
    return engine.run_simulation(num_cycles, dt);
}

// Module definition using Pybind11
PYBIND11_MODULE(interaction_engine, m) {
    m.doc() = "Python bindings for the QVSE Interaction Engine";

    m.def("run_simulation", &run_qvse_simulation,
          "Runs the full atom-vacuum interaction simulation",
          py::arg("delta_e"),
          py::arg("num_cycles"),
          py::arg("dt"));
}
