/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2021 OpenFOAM Foundation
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

Class
    Foam::Vector4D

Description
    Templated 2D Vector derived from VectorSpace adding construction from
    2 components, element access using x() and y() member functions and
    the inner-product (dot-product).

SourceFiles
    Vector2DI.H

\*---------------------------------------------------------------------------*/

#ifndef HeaderVector4D_H
#define HeaderVector4D_H

#include "VectorSpace.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                          Class Vector4D Declaration
\*---------------------------------------------------------------------------*/

template<class Cmpt>
class Vector4D
:
    public VectorSpace<Vector4D<Cmpt>, Cmpt, 4>
{

public:

    //- Equivalent type of labels used for valid component indexing
    typedef Vector4D<label> labelType;


    // Member constants

        //- Rank of Vector4D is 1
        static const direction rank = 1;


    //- Component labeling enumeration
    enum components { X, Y ,Z, P};


    // Constructors

        //- Construct null
        inline Vector4D();

        //- Construct initialised to zero
        inline Vector4D(const Foam::zero);

        //- Construct given VectorSpace
        inline Vector4D(const VectorSpace<Vector4D<Cmpt>, Cmpt, 4>&);

        //- Construct given two components
        inline Vector4D(const Cmpt& vx, const Cmpt& vy, const Cmpt& vz, const Cmpt& p);

        //- Construct from Istream
        inline Vector4D(Istream&);


    // Member Functions

        // Access

            inline const Cmpt& x() const;
            inline const Cmpt& y() const;
            inline const Cmpt& z() const;
            inline const Cmpt& p() const;

            inline Cmpt& x();
            inline Cmpt& y();
            inline Cmpt& z();
            inline Cmpt& p();



        // Operators

            //- Perp dot product (dot product with perpendicular vector)
            inline scalar perp(const Vector4D<Cmpt>& b) const;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// Include inline implementations
#include "Vector4DI.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
