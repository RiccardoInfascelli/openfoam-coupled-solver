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

\*---------------------------------------------------------------------------*/

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template <class Cmpt, typename... Args>
inline Foam::CoupledVector<Cmpt, Args...>::CoupledVector(const Foam::zero)
    : CoupledVector::vsType(Zero)
{}

template <class Cmpt, typename... Args>
template <class Cmpt2>
inline Foam::CoupledVector<Cmpt, Args...>::CoupledVector
(
    const VectorSpace<CoupledVector<Cmpt2, Args...>,
    Cmpt2,
    sizeof...(Args)> &vs
)
:
CoupledVector::vsType(vs)
{}


template <typename Cmpt, typename... Args>
inline Foam::CoupledVector<Cmpt, Args...>::CoupledVector(const Args &... components)
{
    static_assert(sizeof...(components) == nComponents, "Incorrect number of components.");
    std::size_t i = 0;
    ((this->v_[i++] = components), ...); // expression folding
}


template <typename Cmpt, typename... Args>
inline Foam::CoupledVector<Cmpt, Args...>::CoupledVector()
{
    // Initialize components to a default value (e.g., zero)
    for (std::size_t i = 0; i < nComponents; ++i)
    {
        // Default initialization, e.g., zero for numeric typesq
        this->v_[i] = Cmpt(); 
    }
}


template <class Cmpt, typename... Args>
inline Foam::CoupledVector<Cmpt, Args...>::CoupledVector(Istream &is)
    : CoupledVector::vsType(is)
{
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template <typename Cmpt, typename... Args>
inline const Cmpt &Foam::CoupledVector<Cmpt, Args...>::get(std::size_t index) const
{
    if (index >= nComponents)
    {
        throw std::out_of_range("Index out of range in CoupledVector.");
    }
    return this->v_[index];
}

template <typename Cmpt, typename... Args>
inline Cmpt &Foam::CoupledVector<Cmpt, Args...>::get(std::size_t index)
{
    if (index >= nComponents)
    {
        throw std::out_of_range("Index out of range in CoupledVector.");
    }
    return this->v_[index];
}

template <typename Cmpt, typename... Args>
inline auto Foam::CoupledVector<Cmpt, Args...>::names() -> decltype(componentNames)
{
    return componentNames;
}

template <typename Cmpt, typename... Args>
template <std::size_t Index>
inline const Cmpt &Foam::CoupledVector<Cmpt, Args...>::get() const
{
    static_assert(Index < nComponents, "Index out of range in CoupledVector.");
    return this->v_[Index];
}

template <typename Cmpt, typename... Args>
template <std::size_t Index>
inline Cmpt &Foam::CoupledVector<Cmpt, Args...>::get()
{
    static_assert(Index < nComponents, "Index out of range in CoupledVector.");
    return this->v_[Index];
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template <class Cmpt, typename... Args>
inline const Foam::CoupledVector<Cmpt, Args...> &Foam::CoupledVector<Cmpt, Args...>::centre(
    const Foam::List<CoupledVector<Cmpt, Args...>> &) const
{
    return *this;
}


// * * * * * * * * * * * * * * * Global Operators  * * * * * * * * * * * * * //

namespace Foam
{
    template <class Cmpt, typename... Args>
    inline CoupledVector<Cmpt, Args...> operator*(
    const CoupledVector<Cmpt, Args...>& lhs,
    const CoupledVector<Cmpt, Args...>& rhs) 
    {
        CoupledVector<Cmpt, Args...> result;
        for (std::size_t i = 0; i < CoupledVector<Cmpt, Args...>::nComponents; ++i)
        {
            result.get(i) = lhs.get(i) * rhs.get(i);
        }
        return result;
    }
}   

// ************************************************************************* //
