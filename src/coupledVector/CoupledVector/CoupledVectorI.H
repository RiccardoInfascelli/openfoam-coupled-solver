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

template <class... Args>
inline Foam::CoupledVector<Args...>::CoupledVector()
: 
    v_()
{}

template <class... Args>
inline Foam::CoupledVector<Args...>::CoupledVector(const Args &... components)
:
    v_(components...)
{}

template <class... Args>
inline Foam::CoupledVector<Args...>::CoupledVector(Istream &is)
:
    v_()
{
    is >> v_;
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template <class... Args>
template <std::size_t Index>
inline const auto &Foam::CoupledVector<Args...>::get() const
{
    return std::get<Index>(v_);
}

template <class... Args>
template <std::size_t Index>
inline auto &Foam::CoupledVector<Args...>::get()
{
    return std::get<Index>(v_);
}



// * * * * * * * * * * * * * * * Global Operators  * * * * * * * * * * * * * //

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator+=(const CoupledVector &rhs)
{
    v_ += rhs.v_;
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator-=(const CoupledVector &rhs)
{
    v_ -= rhs.v_;
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator*=(const scalar &rhs)
{
    v_ *= rhs;
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator/=(const scalar &rhs)
{
    v_ /= rhs;
}

   // Helper function to print each element of the tuple recursively
    template <std::size_t Index = 0, typename... Args>
    typename std::enable_if<Index == sizeof...(Args), void>::type
    printTuple(Foam::Ostream& os, const std::tuple<Args...>&)
    {
        // Base case: end of recursion
        return;
    }

    template <std::size_t Index = 0, typename... Args>
    typename std::enable_if<Index < sizeof...(Args), void>::type
    printTuple(Foam::Ostream& os, const std::tuple<Args...>& tuple)
    {   
        os << std::get<Index>(tuple);
         if (Index + 1 < sizeof...(Args)) 
            os << ' '; // Print space only if this is not the last element

        printTuple<Index + 1>(os, tuple);  // Recurse to the next element
    }

    // Overloaded operator<< for CoupledVector
    template<typename... Args>
    inline Foam::Ostream& Foam::operator<<(Foam::Ostream& os, const Foam::CoupledVector<Args...>& vec)
    {
        os << '(';
        printTuple(os, vec.v_);  // Print each element in the tuple
        os << ')';
        return os;
    }


// ************************************************************************* //
