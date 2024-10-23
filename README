# Compilation tutorial

## Project Structure
The repository ` aeroHPCgroupB ` is assumed to be placed in the `/home/student/OpenFOAM/` directory.
You should have something like this:
/home/student/OpenFOAM/aeroHPCgroupB/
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

## Where to create new files
New files should be written in subdirectories in the ` src/` directory and have their own Make directory.
See `src/test` for an example. 
For each new directory in `src`, the Allwmake in ` src` should include (for test directory example)

` wmake $targetType test`

## How to compile
In the main repo folder run:
```console
./Allwmake
```



# Notes:

in $FOAM_SRC/finiteVolume/fvMatrices/fvMatrix/fvMatrixSolve.C:87

        return solveCoupled(solverControls);
        

<Type> : scalar, vector
 
 SolverPerformance<Type> solveCoupled(const dictionary&);
 
 
-------------- 
 
In $FOAM_SRC/finiteVolume/fvMatrices/fvMatrix/fvMatrixSolve.C:237
 
     LduMatrix<Type, scalar, scalar> coupledMatrix(psi.mesh());


---------------

TODO:

1) MATRIX ASSEMBLY for pU ---> library

2) IMPLICIT pressure gradient -> library

3) coupled solution ---> solver level

4) tutorial test case: incompressible, laminar cavity case.





