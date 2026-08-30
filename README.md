# OpenFOAM Coupled Solver

Extension of **OpenFOAM v12** for the development of coupled PDE solvers using block matrices and LDU addressing.

Team project developed by a group of 10 students for the **High Performance Scientific Computing in Aerospace** course at Politecnico di Milano.

The project explores the extension of OpenFOAM's standard segregated approach toward coupled solution strategies, with particular focus on block-matrix construction, variable coupling, and compatibility with OpenFOAM's existing finite-volume infrastructure.

## Project Structure

The repository is assumed to be placed in the `/home/student/OpenFOAM/` directory:

```text
/home/student/OpenFOAM/openfoam-coupled-solver/
├── Allwmake
├── COPYING
├── README
├── README.org
├── applications
├── bin
├── doc
├── etc
├── platforms
├── run
├── src
├── tutorials
└── wmake
```

## Where to create new files

New libraries should be written in subdirectories called `libName` inside the `src/` directory and should contain their own `Make` directory.

The `Make` directory should contain:

- `Make/files`, listing the files to compile;
- `Make/options`, containing the required compilation flags.

See `src/test` for an example and `src/Readme.md` for additional details.

For each new directory in `src`, the `Allwmake` file should include:

```console
wmake $targetType <libName>
```

## How to compile

From the main repository directory:

```console
./Allwmake
```

If a `Permission Denied` error occurs:

```console
chmod +x Allwmake
cd src
chmod +x Allwmake
cd ..
./Allwmake
```

## Development Notes

Relevant modifications to OpenFOAM include:

```text
$FOAM_SRC/finiteVolume/fvMatrices/fvMatrix/fvMatrixSolve.C
```

with the coupled-solver interface:

```cpp
return solveCoupled(solverControls);

SolverPerformance<Type> solveCoupled(const dictionary&);
```

and the construction of a coupled LDU matrix:

```cpp
LduMatrix<Type, scalar, scalar> coupledMatrix(psi.mesh());
```

Several implementation strategies are preserved in separate branches of this repository, including approaches based on custom block addressing and different `BlockMatrix` implementations.

## Individual Report

My individual report on the project is available [here](report/openfoam_coupled_solver_report.pdf).

## Future Work

1. Complete matrix assembly for coupled pressure-velocity systems.
2. Implement implicit pressure-gradient coupling.
3. Integrate the coupled solution strategy at solver level.
4. Validate the implementation on an incompressible laminar cavity test case.


