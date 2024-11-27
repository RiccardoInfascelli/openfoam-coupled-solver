/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2022-2023 OpenFOAM Foundation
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

\*---------------------------------------------------------------------------*/

#include "incompressibleCoupled.H"
#include "localEulerDdtScheme.H"
#include "linear.H"
#include "addToRunTimeSelectionTable.H"

#include "fvcGrad.H"
#include "fvmDiv.H"


// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace solvers
{
    defineTypeNameAndDebug(incompressibleCoupled, 0);
    addToRunTimeSelectionTable(solver, incompressibleCoupled, fvMesh);
}
}


// * * * * * * * * * * * * * Private Member Functions  * * * * * * * * * * * //



// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::solvers::incompressibleCoupled::incompressibleCoupled(fvMesh& mesh)
:
    incompressibleFluid(mesh),
    scalarVars_(new volScalarField(p_)),
    vectorVars_(new volVectorField(U_))
{

    //Info<< "mesh.solution(): " << mesh.solution().subDict("solvers").subDict("pU") << endl;
    //const dictionary& dict = mesh.solution().subDict("flowSolver");
    
    //NotImplemented;
}

    

// * * * * * * * * * * * * * * * * Destructor  * * * * * * * * * * * * * * * //

Foam::solvers::incompressibleCoupled::~incompressibleCoupled()
{}


// * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * * //

void Foam::solvers::incompressibleCoupled::prePredictor()
{
    //if (pimple.predictTransport())
    {
    //    momentumTransport->predict();
    }
}


void Foam::solvers::incompressibleCoupled::thermophysicalPredictor()
{}


void Foam::solvers::incompressibleCoupled::pressureCorrector()
{

    Info<< "insert the block-coupled solution here" << endl;

    while (pimple.correct())
    {

        //volVectorField& U(U_);

        //- Construct and optionally solve the momentum equation       
        // tUEqn =
        // (
        //     fvm::ddt(U) +  fvm::div(phi, U)
        //     + MRF.DDt(U)
        //     + momentumTransport->divDevSigma(U)
        //     ==
        //     fvModels().source(U)
        // );
        // fvVectorMatrix& UEqn = tUEqn.ref();

        //correctPressure();
    }

//    tUEqn.clear();
}

void Foam::solvers::incompressibleCoupled::postSolve()
{}


// ************************************************************************* //
