from setuptools import setup, Extension
import pybind11

# Define the C++ extension modules
ext_modules = [
    Extension(
        'vacuum_modeler',
        ['src/vacuum_modeler/casimir_solver.cpp', 'src/vacuum_modeler/bindings.cpp'],
        include_dirs=[pybind11.get_include()],
        language='c++',
    ),
    Extension(
        'interaction_engine',
        ['src/interaction_engine/engine.cpp', 'src/interaction_engine/wrapper.cpp'],
        include_dirs=[pybind11.get_include()],
        language='c++',
        extra_compile_args=['-std=c++20', '-fopenmp'],
        extra_link_args=['-fopenmp'],
    ),
]

setup(
    name='qvse_simulation',
    version='0.3.0',
    author='Jules',
    author_email='jules@agent.dev',
    description='A Quantum Vacuum Simulation Environment (QVSE).',
    ext_modules=ext_modules,
)
