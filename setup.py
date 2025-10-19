from setuptools import setup, Extension
import pybind11

# Define the C++ extension module
ext_modules = [
    Extension(
        'vacuum_modeler',
        ['src/vacuum_modeler/casimir_solver.cpp', 'src/vacuum_modeler/bindings.cpp'],
        include_dirs=[pybind11.get_include()],
        language='c++'
    ),
]

setup(
    name='vacuum_modeler',
    version='0.1.0',
    author='Jules',
    author_email='jules@agent.dev',
    description='QVSE vacuum modeler with Casimir effect solver.',
    ext_modules=ext_modules,
)
