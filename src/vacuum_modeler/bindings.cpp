#include <pybind11/pybind11.h>
#include "casimir_solver.h"

namespace py = pybind11;

PYBIND11_MODULE(vacuum_modeler, m) {
    m.doc() = "Python wrapper for the QVSE vacuum_modeler module.";

    m.def("calculate_casimir_force", &calculate_casimir_force,
          "Calculates the Casimir force per unit area between two parallel conductive plates.",
          py::arg("a"));
}
