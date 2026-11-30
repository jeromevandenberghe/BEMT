# BEMT

Blade Element Momentum Theory solver developed in C++ with a Python interface based on pybind11.

The project aims to provide a modular implementation of BEMT for propeller performance analysis and coupling with aerodynamic wing solvers. It contains implementations of the Conway and Johnson wake models to evaluate velocity fields in the propeller wake.

## Features

- Blade Element Momentum Theory (BEMT) for propeller performance calculations.
- Evaluation of propeller thrust, power and efficiency.
- Conway-Johnson and Conway-BEMT wake models for propeller induced velocity fields.
- C++ solver with Python bindings through pybind11.

## Installation

The following instructions are intended for Linux (Ubuntu).

### 1. Install system dependencies

Install Git, a C++ compiler, and Python development tools:

```bash
sudo apt update
sudo apt install git build-essential python3-dev python3-venv
```

### 2. Clone the repository

Open a terminal and run:

```bash
git clone https://github.com/jeromevandenberghe/BEMT.git
cd BEMT
```

### 3. Create a virtual environment

Create a Python virtual environment to isolate the project's dependencies:

```bash
python3 -m venv bemt_env
```

Activate the environment:

```bash
source bemt_env/bin/activate
```

Once activated, `(bemt_env)` should appear at the beginning of your terminal prompt.

### 4. Install the dependencies

Upgrade pip:

```bash
python -m pip install --upgrade pip
```

Install the required Python libraries and build tools:

```bash
python -m pip install -r requirements.txt
```

### 5. Install BEMT

Install BEMT in editable mode:

```bash
python -m pip install -e .
```

Editable mode allows modifications to the Python source code without reinstalling the package. Changes to the C++ source code require rebuilding the extension (rerun the installation command).

## Verify the Installation

Run the X-57 high-lift propeller example:

```bash
python tests/x57/test_x57_prop.py
```
