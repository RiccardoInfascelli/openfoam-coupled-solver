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

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

    template <class T>
    class List;

    /*---------------------------------------------------------------------------*\
                               Class CoupledVector Declaration
    \*---------------------------------------------------------------------------*/

    template <class Cmpt, class... Args>
    class CoupledVector
        : public VectorSpace<CoupledVector<Cmpt, Args...>, Cmpt, sizeof...(Args)>
    {

    public:
        //- Equivalent type of labels used for valid component indexing
        typedef CoupledVector<label> labelType;

        // Member constants

        //- Rank of Vector is 1
        static const direction rank = 1;

        // - Number of components
        static const direction nComponents = sizeof...(Args);

        //- Component naming using a tuple of strings for identication
        static const std::tuple<Args...> componentNames;

        // Constructors

        //- Construct initialised to zero
        inline CoupledVector(const Foam::zero);

        //- Construct given VectorSpace of the same rank
        template <class Cmpt2>
        inline CoupledVector(const VectorSpace<CoupledVector<Cmpt2, Args...>, Cmpt2, sizeof...(Args)> &);

        //- Construct given an arbitrary number of components
        inline CoupledVector(const Args &... components);

        //- Construct from Istream
        inline CoupledVector(Istream &);

        inline CoupledVector();

        // Member Functions

        // Access

        //- Access elements by index
        const Cmpt &get(std::size_t index) const;
        Cmpt &get(std::size_t index);

        //- Get the tuple of component names
        auto names() -> decltype(componentNames);

        //- Get a specific component by name using a compile-time index
        template <std::size_t Index>
        const Cmpt &get() const;

        template <std::size_t Index>
        Cmpt &get();

        //- Return *this (used for point which is a typedef to CoupledVector<scalar>.
        inline const CoupledVector<Cmpt, Args...> &centre(
            const Foam::List<CoupledVector<Cmpt, Args...>> &) const;
   
    };
template <class Cmpt, class... Args>
inline CoupledVector<Cmpt, Args...> operator*(
    const CoupledVector<Cmpt, Args...>& lhs,
    const CoupledVector<Cmpt, Args...>& rhs);  
    // Friend function to define the multiplication operator

// typedef CoupledVector<Cmpt> type;

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "CoupledVectorI.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
