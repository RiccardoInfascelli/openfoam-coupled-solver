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
    Foam::CoupledVector

Description
    Templated 4D CoupledVector derived from VectorSpace adding construction from
    4 components, element access using x(), y(), z() and p() member functions and
    the inner-product (dot-product) and cross product operators.

    A centre() member function which returns the CoupledVector for which it is called
    is defined so that point which is a typedef to CoupledVector\<scalar\> behaves as
    other shapes in the shape hierarchy.

SourceFiles
    CoupledVectorI.H

\*---------------------------------------------------------------------------*/

#ifndef CoupledVector_H
#define CoupledVector_H

#include "VectorSpace.H"
#include "IOstreams.H"
#include "scalarList.H"
#include <tuple>

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

    template <class T>
    class List;

    /*---------------------------------------------------------------------------*\
                               Class CoupledVector Declaration
    \*---------------------------------------------------------------------------*/

    template <class... Args>
    class CoupledVector
    {

    public:

        std::tuple<Args...> v_;

        //Static Member constants

            //- Rank of Vector is 1
            static const direction rank = 1;

            // - Number of components
            static const direction nComponents = sizeof...(Args);

            // - Dimensionality of Space
            static const direction dimension = nComponents;

            // - CoupledVector is a column vector by default
            static const direction mRows = nComponents;
            static const direction nCols = 1;


        // Constructors

            // - Default constructor
            inline CoupledVector();

            // - Construct from a list of components
            inline CoupledVector(const Args &... components);

            // - Construct from Istream
            inline CoupledVector(Istream &is);

        // Member Functions

            // - Access element with compile-time index (read-only)
            template <std::size_t Index>
            inline const auto &get() const;

            // - Access element with compile-time index (read-write)
            template <std::size_t Index>
            inline auto &get();

            


        // Member Operators

            inline CoupledVector<Args...> operator+(const CoupledVector<Args...>& rhs) const;

            inline CoupledVector<Args...> operator-(const CoupledVector<Args...>& rhs) const;

            inline CoupledVector<Args...> operator*(const scalar& scalarValue) const;

            inline CoupledVector<Args...> operator/(const scalar& scalarValue) const;

            inline void operator+=(const CoupledVector &rhs);

            inline void operator-=(const CoupledVector &rhs);

            inline void operator*=(const scalar &rhs);

            inline void operator/=(const scalar &rhs);

};

template <class... Args>
inline Ostream& operator<<(Foam::Ostream& os, const CoupledVector<Args...>& vec);


    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //


} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "CoupledVectorI.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
