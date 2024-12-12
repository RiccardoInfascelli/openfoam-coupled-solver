/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2023 OpenFOAM Foundation
     \\/     M anipulation  |
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Application
    icoFoam

Description
    Transient solver for incompressible, laminar flow of Newtonian fluids.

\*---------------------------------------------------------------------------*/

#include "argList.H"
#include "pisoControl.H"
#include "pressureReference.H"
#include "findRefCell.H"
#include "constrainPressure.H"
#include "constrainHbyA.H"
#include "adjustPhi.H"

#include "fvcDdt.H"
#include "fvcGrad.H"
#include "fvcFlux.H"

#include "fvmDdt.H"
#include "fvmDiv.H"
#include "fvmLaplacian.H"
#include "vectorUp.H"
#include "fvEquation.H"
#include "fvImplicit.H"
#include "fvTerm.H"
#include "BlockMatrix.H"
#include "plusOp.H"
using namespace Foam;


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

int main(int argc, char *argv[])
{
    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"

    pisoControl piso(mesh);

    #include "createFields.H"
    #include "initContinuityErrs.H"

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

    Info<< "\nStarting time loop\n" << endl;
    fvVectorMatrix UEqn
        (
            fvm::ddt(U)
          + fvm::div(phi, U)
          - fvm::laplacian(nu, U)
        );
    /*
    Info << "UEqn: " << UEqn.psi().size() << endl;
    BlockMatrix<VectorUp> BlockM(UEqn, UEqn, UEqn, UEqn);

    BlockM.insertCoupling<vector>(fvm::div(phi, U), Coupling::u, Coupling::p);
    BlockM.insertCoupling<vector>(fvm::ddt(U), Coupling::p, Coupling::u);

    BlockM.printDiagBlockList();
    BlockM.printLowerBlockList();
    BlockM.printUpperBlockList();
    BlockM.printGlobalDiag();
    BlockM.printGlobalLower();
    BlockM.printGlobalUpper();
    BlockM.printLduAddressing();

    */
   fvImplicit<vector> implcitGrad(fvm::ddt(U) + fvm::laplacian(nu, U));
   fvEquation eqn(implcitGrad + UEqn);

    // TODO: fix + operator return type (now wrongly returns void)
   BlockMatrix<vector> BlockM(UEqn + implcitGrad);




    
    return 0;
}
    /*
    while (runTime.loop())
    {
        Info<< "Time = " << runTime.userTimeName() << nl << endl;

        // blockMatrix<vector> UEqn(
        //     fvm::ddt(U)
        //   + fvm::div(phi, U)
        //   - fvm::laplacian(nu, U)
        // );

        //P is a VolScalarField which is a typename for volField<scalar>, volField = GeometricField<Type,PatchField,GeoMesh>
        Info << "p " << p.primitiveField() << endl;
        //Info << "grad(p) " << fvc::grad(p) << endl;
        //UEqn.updateMatrix(/*fvc::grad(p));
        //UEqn.info();
        return 0;
        #include "CourantNo.H"

        // Momentum predictor

        /*fvVectorMatrix UEqn
        (
            fvm::ddt(U)
          + fvm::div(phi, U)
          - fvm::laplacian(nu, U)
        );

        if (piso.momentumPredictor())
        {
            solve(UEqn.coupled == -fvc::grad(p));
        }

        // --- PISO loop
        while (piso.correct())
        {
            volScalarField rAU(1.0/UEqn.coupled.A());
            volVectorField HbyA(constrainHbyA(rAU*UEqn.coupled.H(), U, p));
            surfaceScalarField phiHbyA
            (
                "phiHbyA",
                fvc::flux(HbyA)
              + fvc::interpolate(rAU)*fvc::ddtCorr(U, phi)
            );

            adjustPhi(phiHbyA, U, p);

            // Update the pressure BCs to ensure flux consistency
            constrainPressure(p, U, phiHbyA, rAU);

            // Non-orthogonal pressure corrector loop
            while (piso.correctNonOrthogonal())
            {
                // Pressure corrector

                fvScalarMatrix pEqn
                (
                    fvm::laplacian(rAU, p) == fvc::div(phiHbyA)
                );

                pEqn.setReference(pRefCell, pRefValue);

                pEqn.solve();

                if (piso.finalNonOrthogonalIter())
                {
                    phi = phiHbyA - pEqn.flux();
                }
            }

            #include "continuityErrs.H"

            U = HbyA - rAU*fvc::grad(p);
            U.correctBoundaryConditions();
        }

        runTime.write();

        Info<< "ExecutionTime = " << runTime.elapsedCpuTime() << " s"
            << "  ClockTime = " << runTime.elapsedClockTime() << " s"
            << nl << endl;
    }

    Info<< "End\n" << endl;

    return 0;
}
*/

// ************************************************************************* //
