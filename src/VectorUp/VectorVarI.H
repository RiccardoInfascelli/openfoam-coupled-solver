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
inline Foam::VectorUp<Cmpt, Args...>::VectorUp()
{
}

template <class Cmpt, typename... Args>
inline Foam::VectorUp<Cmpt, Args...>::VectorUp(const Foam::zero)
    : VectorUp::vsType(Zero)
{
}

template <class Cmpt, typename... Args>
template <class Cmpt2>
inline Foam::VectorUp<Cmpt, Args...>::VectorUp(
    const VectorUpSpace<VectorUp<Cmpt2>, Cmpt2, nComponents> &vs)
    : VectorUp::vsType(vs)
{
}

template <typename Cmpt, typename... Args>
inline VectorUp<Cmpt, Args...>::VectorUp(const Cmpt &...components)
{
    static_assert(sizeof...(components) == nComponents, "Incorrect number of components.");
    std::size_t i = 0;
    ((this->v_[i++] = components), ...); // expression folding
}

template <class Cmpt, typename... Args>
inline Foam::VectorUp<Cmpt, Args...>::VectorUp(Istream &is)
    : VectorUp::vsType(is)
{
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template <typename Cmpt, typename... Args>
inline const Cmpt &VectorUp<Cmpt, Args...>::get(std::size_t index) const
{
    if (index >= nComponents)
    {
        throw std::out_of_range("Index out of range in VectorUp.");
    }
    return this->v_[index];
}

template <typename Cmpt, typename... Args>
inline Cmpt &VectorUp<Cmpt, Args...>::get(std::size_t index)
{
    if (index >= nComponents)
    {
        throw std::out_of_range("Index out of range in VectorUp.");
    }
    return this->v_[index];
}

template <typename Cmpt, typename... Args>
inline auto VectorUp<Cmpt, Args...>::names() -> decltype(componentNames)
{
    return componentNames;
}

template <typename Cmpt, typename... Args>
template <std::size_t Index>
inline const Cmpt &VectorUp<Cmpt, Args...>::get() const
{
    static_assert(Index < nComponents, "Index out of range in VectorUp.");
    return this->v_[Index];
}

template <typename Cmpt, typename... Args>
template <std::size_t Index>
inline Cmpt &VectorUp<Cmpt, Args...>::get()
{
    static_assert(Index < nComponents, "Index out of range in VectorUp.");
    return this->v_[Index];
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template <class Cmpt, typename... Args>
inline const Foam::VectorUp<Cmpt, Args...> &Foam::VectorUp<Cmpt>::centre(
    const Foam::List<VectorUp<Cmpt>> &) const
{
    return *this;
}

// * * * * * * * * * * * * * * * Global Operators  * * * * * * * * * * * * * //

/*namespace Foam
{

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //



    // * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //


    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam
*/
// ************************************************************************* //
