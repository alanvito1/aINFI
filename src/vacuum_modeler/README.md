# Vacuum Modeler Module

This module contains the C++ implementation of the Casimir force solver and its Python wrapper.

## Building the Module

To build the C++ extension for local development, you need to have a C++ compiler and Python development headers installed. Then, you can install the necessary Python packages and build the extension using the following commands:

```bash
# Install dependencies
pip install pybind11 setuptools pytest numpy

# Build the extension in-place
python setup.py build_ext --inplace
```

## Running Tests

After a successful build, the compiled module `vacuum_modeler.cpython-312-x86_64-linux-gnu.so` (the exact name may vary depending on your system) will be placed in the root of the repository.

To run the tests, execute `pytest` from the root of the repository:

```bash
# Add the current directory to the PYTHONPATH
export PYTHONPATH=$PYTHONPATH:.

# Run the test suite
pytest
```
