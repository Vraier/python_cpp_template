# Python Template for C++ (and possible CUDA) Bindings

Small template project to get python code with c++ bindings working. 
Uses `uv`, `scikit-build-core`, and `nanobind` and should be easy to get running.
The most important files are the following:

- `pyproject.toml`: The main configuration file. It tells uv what dependencies to install and specifies scikit-build-core as the engine that handles building C++ code.
- `CMakeLists.txt`: Defines what C++ files are compiled. It detects OpenMP for CPU parallelism, and checks for CUDA for GPU support.
- `src/cpp/bindings.cpp`: File used by nanobind to create the Python-C++ interface (_core). This is a compiled binary that can be called from Python code
- `src/python_cpp_template/`: Contains Python code of the bindings. User-friendly interface that can do data type conversion.


## Prerequisites
Only need to install **[uv](https://docs.astral.sh/uv/)**:
```bash
# MacOS / Linux
curl -LsSf https://astral.sh/uv/install.sh | sh

# Windows
powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
```

## Installation
Clone the repository and use `uv` to build and run the code:
```bash
# Create a virtual environment
uv venv

# Compile the C++ backend 
# The -v flag enable verbose output, useful for debugging
# The -e flag allows us to change .py files without needing to reinstall. 
# We only have to reinstall after .cpp/.h files change
uv pip install -e -v .

# Run a script using the environment
uv run experiments/demo_square.py

# After modifying .cpp/.h file we have to reinstall
uv pip install -e . && uv run experiments/demo_square.py
```

## Tests

Unittests can be run by calling 
```bash
uv run pytest
```

