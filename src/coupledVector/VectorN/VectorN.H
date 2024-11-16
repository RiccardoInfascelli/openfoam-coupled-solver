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
    Foam::VectorN

Description
    Templated 4D VectorN derived from VectorSpace adding construction from
    4 components, element access using x(), y(), z() and p() member functions and
    the inner-product (dot-product) and cross product operators.

    A centre() member function which returns the VectorN for which it is called
    is defined so that point which is a typedef to VectorN\<scalar\> behaves as
    other shapes in the shape hierarchy.

SourceFiles
    VectorNI.H

\*---------------------------------------------------------------------------*/

#ifndef VectorN_H
#define VectorN_H

#include "VectorSpace.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

    template <class T>
    class List;

    /*---------------------------------------------------------------------------*\
                               Class VectorN Declaration
    \*---------------------------------------------------------------------------*/

    template <class Cmpt, std::size_t N>
    class VectorN : public VectorSpace<VectorN<Cmpt, N>, Cmpt, N>
    {
// vectorspace vuole 3 argomenti: la classe stessa, il tipo degli argomenti e il numero di argomenti,
// lasciando Args... se si crea un VectorN<scalar, scalar> il numero di argomenti in VectorSpace è 4.
// è possibile usare template<class Cmpt, std::size_t N> per definire il numero di componenti e poi usare
// public VectorSpace<VectorN<Cmpt, N>, N, N> ?
    public:

        typedef VectorN<label, N> labelType;

        //Static Member constants

            //- Rank of Vector is 1
            static const direction rank = 1;

            // - Number of components
            static const direction nComponents = N;

            // - Dimensionality of Space
            static const direction dimension = nComponents;

            // - VectorN is a column vector by default
            static const direction mRows = nComponents;
            static const direction nCols = 1;


        // Constructors

            // - Default constructor
            inline VectorN();

            //- Construct initialised to zero
            inline VectorN(const Foam::zero);

            //- Construct given VectorSpace
            inline VectorN(const VectorSpace<VectorN<Cmpt, N>, Cmpt, N>&);

            // - Construct from a list of components
            template<class... Args>
            inline VectorN(const Args &... components);

            // - Construct from Istream
            inline VectorN(Istream &is);

        // Member Functions

            // - Access element with compile-time index (read-only)
            inline const auto &get(std::size_t Index) const;

            // - Access element with compile-time index (read-write)
            inline auto &get(std::size_t Index);

};

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "VectorNI.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
