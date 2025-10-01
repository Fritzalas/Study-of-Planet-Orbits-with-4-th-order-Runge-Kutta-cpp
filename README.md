# RKForce2: 2-Body RK4 Integration in C++

This repository contains a C++ implementation of a **Runge-Kutta 4th order (RK4) integrator** for a two-body system (or a 2D force problem). The implementation mirrors an original Fortran version and computes positions, velocities, and energies over time.

---

## Files

* **`RKForce2.h`** – Header file defining the `RKForce2` class, its variables, and member functions.
* **`RKForce2.cpp`** – Implementation of `RKForce2` methods, including:

  * Derivative computation (`f`)
  * Energy calculation (`energy`)
  * Single RK4 step (`rkstep`)
* **`main.cpp`** – Example program for using `RKForce2`:

  * Accepts user input for parameters and initial conditions
  * Runs RK4 integration over specified time range
  * Writes time evolution data to `voli.dat`

---

## Features

* **RK4 Integration** for 4-dimensional system (x1, x2, v1, v2)
* Computes **energy** at each step
* Input of force constants `k1` and `k2`
* Outputs full time evolution of positions, velocities, and energy
* Matches behavior of original Fortran code for reproducibility

---

## Compilation

```bash
g++ -std=c++11 main.cpp RKForce2.cpp -o rkforce2
```

---

## Usage

```bash
./rkforce2
```

* The program will prompt for:

  1. `k1` and `k2` constants
  2. Number of time steps `Nt`
  3. Initial time `ti` and final time `tf`
  4. Initial state vector `x0` (4 values: x1, x2, v1, v2)

* Output file:

  * `voli.dat` contains columns: `t x1 x2 v1 v2 energy`

**Example Input:**

```
Enter k1 and k2: 1 0
Enter Nt: 1000
Enter ti and tf: 0 10
Enter initial values (x0[4]): 1 0 0 1
```

---

## Dependencies

* C++11 or higher
* Standard libraries (`<vector>`, `<cmath>`, `<iostream>`, `<fstream>`)

---

## Notes

* The RK4 step `rkstep` updates the state vector exactly like the original Fortran code.
* Energy is calculated as kinetic plus potential energy.
* Designed for experimentation with 2D force systems and can be extended for similar multi-body simulations.

---

## Output

* **`voli.dat`**: Contains time evolution of the system.

  * Columns: `t x1 x2 v1 v2 energy`
* Can be plotted with Python, Gnuplot, or other visualization tools.

---

## Author

C++ implementation adapted from a Fortran 2-body RK4 simulation.
