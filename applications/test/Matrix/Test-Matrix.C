/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2018 OpenFOAM Foundation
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

#include "MatrixBlock.H"
#include "SquareMatrix.H"
#include "vector.H"
#include "tensor.H"
#include "IFstream.H"

using namespace Foam;

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //
// Main program:

int main(int argc, char *argv[])
{


// hmmz = [
//     1 3 0  3 0 0  0 0 0
//     2 1 3  0 3 0  0 0 0
//     0 2 1  0 0 3  0 0 0

//     2 0 0  1 3 0  3 0 0
//     0 2 0  2 1 3  0 3 0
//     0 0 2  0 2 1  0 0 3

//     0 0 0  2 0 0  1 3 0
//     0 0 0  0 2 0  2 1 3
//     0 0 0  0 0 2  0 2 1
// ]*j;

    // global addressing
    SquareMatrix<scalar> hmm(9,Zero);

    hmm(0,0) = 1;
    hmm(0,1) = 3;
    hmm(0,3) = 3;
    hmm(1,0) = 2;
    hmm(1,1) = 1;
    hmm(1,2) = 3;
    hmm(1,4) = 3;
    hmm(2,1) = 2;
    hmm(2,2) = 1;
    hmm(2,5) = 3;
    hmm(3,0) = 2;
    hmm(3,3) = 1;
    hmm(3,4) = 3;
    hmm(3,6) = 3;
    hmm(4,1) = 2;
    hmm(4,3) = 2;
    hmm(4,4) = 1;
    hmm(4,5) = 3;
    hmm(4,7) = 3;
    hmm(5,2) = 2;
    hmm(5,4) = 2;
    hmm(5,5) = 1;
    hmm(5,8) = 3;
    hmm(6,3) = 2;
    hmm(6,6) = 1;
    hmm(6,7) = 3;
    hmm(7,4) = 2;
    hmm(7,6) = 2;
    hmm(7,7) = 1;
    hmm(7,8) = 3;
    hmm(8,5) = 2;
    hmm(8,7) = 2;
    hmm(8,8) = 1;


    // local addressing: start from block (0,1), elem (sRow, sCol)
    const label sRow = 0;
    const label sCol = 3;

    MatrixBlock<SquareMatrix<scalar>> local(hmm,3,3,sRow,sCol);

    // local coords
    const label lRow= 2;
    const label lCol= 2;

    // global coords
    const label gRow = sRow + lRow;
    const label gCol = sCol + lCol;    

    
    Info<< nl
        << "--------------------------" << nl
        << "Addressing" << endl; 
    
    // elem (2:2) = (2:5)
    Info<< "    - global: hmm(" << gRow << "," << gCol << ") = "
        << hmm(gRow,gCol) << endl;

    Info<< "    - local:    m(" << lRow << "," << lCol << ") = "
        << local(lRow,lCol) << nl
        << "--------------------------" << endl;

    //- ------------------------------------------------------------------------

    // create multiple matrices.
    List<SquareMatrix<scalar>> ms(4);

    forAll(ms, i)
    {
        ms[i] = (i+1)*hmm;
    }

    Info<< "\nEnd\n" << endl;

    return 0;
}


// ************************************************************************* //
