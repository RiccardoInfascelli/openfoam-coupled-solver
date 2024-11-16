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

template <class Cmpt, std::size_t N>
inline Foam::VectorN<Cmpt, N>::VectorN()
{}

template<class Cmpt, std::size_t N>
inline Foam::VectorN<Cmpt, N>::VectorN(const Foam::zero)
:
    VectorN::vsType(Zero)
{}

template<class Cmpt, std::size_t N>
inline Foam::VectorN<Cmpt, N>::VectorN(const VectorSpace<VectorN<Cmpt, N>, Cmpt, N>& vs)
:
    VectorN::vsType(vs)
{}

template<class Cmpt, std::size_t N>
template<class... Args>
inline Foam::VectorN<Cmpt, N>::VectorN(const Args &... components)
{
    std::size_t i = 0;
    for (const auto &component : {components...})
    {
        this->v_[i++] = component;
    }
}

template<class Cmpt, std::size_t N>
inline Foam::VectorN<Cmpt, N>::VectorN(Istream &is)
:
    VectorN::vsType(is)
{}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Cmpt, std::size_t N>
inline const auto &Foam::VectorN<Cmpt, N>::get(std::size_t Index) const
{
    return this->v_[Index];
}

template<class Cmpt, std::size_t N>
inline auto &Foam::VectorN<Cmpt, N>::get(std::size_t Index)
{
    return this->v_[Index];
}



// * * * * * * * * * * * * * * * Global Operators  * * * * * * * * * * * * * //
// questi operatori dovrebbero essere già eseguiti dal VectorSpace sottostante a VectorN
/*
template <class Cmpt, std::size_t N>
inline const auto &Foam::VectorN<Args...>::operator[](std::size_t index) const
{
    return v_[index];
}

template <class Cmpt, std::size_t N>
inline auto &Foam::VectorN<Cmpt, N>::operator[](std::size_t index)
{
    return v_[index];
}

template <class Cmpt, std::size_t N>
inline void Foam::VectorN<Cmpt, N>::operator+=(const VectorN &rhs)
{
    this->v_ += rhs.v_;
}

template <class Cmpt, std::size_t N>
inline void Foam::VectorN<Cmpt, N>::operator-=(const VectorN &rhs)
{
    this->v_ -= rhs.v_;
}

template <class Cmpt, std::size_t N>
inline void Foam::VectorN<Cmpt, N>::operator*=(const scalar &rhs)
{
    this->v_ *= rhs;
}

template <class Cmpt, std::size_t N>
inline void Foam::VectorN<Cmpt, N>::operator/=(const scalar &rhs)
{
    this->v_ /= rhs;
}
*/

// ************************************************************************* //
