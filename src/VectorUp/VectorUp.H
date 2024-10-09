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
    Foam::VectorUp

Description
    Templated 4D VectorUp derived from VectorSpace adding construction from
    4 components, element access using x(), y(), z() and p() member functions and
    the inner-product (dot-product) and cross product operators.

    A centre() member function which returns the VectorUp for which it is called
    is defined so that point which is a typedef to VectorUp\<scalar\> behaves as
    other shapes in the shape hierarchy.

SourceFiles
    VectorUpI.H

\*---------------------------------------------------------------------------*/

#ifndef VectorUp_H
#define VectorUp_H

#include "VectorSpace.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

template<class T> class List;

/*---------------------------------------------------------------------------*\
                           Class VectorUp Declaration
\*---------------------------------------------------------------------------*/

template<class Cmpt>
class VectorUp
:
    public VectorSpace<VectorUp<Cmpt>, Cmpt, 4>
{

public:

    //- Equivalent type of labels used for valid component indexing
    typedef VectorUp<label> labelType;


    // Member constants

        //- Rank of Vector is 1
        static const direction rank = 1;


    //- Component labeling enumeration
    enum components { X, Y, Z, P};


    // Constructors

        //- Construct null
        inline VectorUp();

        //- Construct initialised to zero
        inline VectorUp(const Foam::zero);

        //- Construct given VectorSpace of the same rank
        template<class Cmpt2>
        inline VectorUp(const VectorSpace<VectorUp<Cmpt2>, Cmpt2, 4>&);

        //- Construct given three components
        inline VectorUp(const Cmpt& vx, const Cmpt& vy, const Cmpt& vz, const Cmpt& p);

        //- Construct from Istream
        inline VectorUp(Istream&);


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

        //- Return *this (used for point which is a typedef to VectorUp<scalar>.
        inline const VectorUp<Cmpt>& centre
        (
            const Foam::List<VectorUp<Cmpt>>&
        ) const;
};


template<class Cmpt>
class typeOfRank<Cmpt, 1>
{
public:

    typedef VectorUp<Cmpt> type;
};


template<class Cmpt>
class symmTypeOfRank<Cmpt, 1>
{
public:

    typedef VectorUp<Cmpt> type;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "VectorUpI.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
