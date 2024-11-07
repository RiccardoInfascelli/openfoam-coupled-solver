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
inline Foam::CoupledVector<Args...>::CoupledVector
(
    const Args &... components
)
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

// TODO: rename into component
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


// * * * * * * * * * * * * * * * Member Operators  * * * * * * * * * * * * * //

// TODO: these are global operators
template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator+
(
    const Foam::CoupledVector<Args...>& rhs
)const 
{
    CoupledVector<Args...> result;
    addElements<0>(result, *this, rhs);
    return result;
}

//- Overload for the base case. The template overload is 
// ignored if the Index is equal to the size of the tuple.
template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator-
(
    const Foam::CoupledVector<Args...>& rhs
)const 
{
    CoupledVector<Args...> result;
    subElements<0>(result, *this, rhs);
    return result;
}


template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator*
(
    const double& scalarValue
)const 
{
    CoupledVector<Args...> result;
    mulElements<0>(result, *this, scalarValue);
    return result;
}


template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator/
(
    const double& scalarValue
)const 
{
    CoupledVector<Args...> result;
    divElements<0>(result, *this, scalarValue);
    return result;
}


template <class... Args>
inline void Foam::CoupledVector<Args...>::operator+=
(
    const CoupledVector &rhs
)
{
    addElements<0>(*this, *this, rhs);
}


template <class... Args>
inline void Foam::CoupledVector<Args...>::operator-=
(
    const CoupledVector &rhs
)
{
    subElements<0>(*this, *this, rhs);
}


template <class... Args>
inline void Foam::CoupledVector<Args...>::operator*=
(
    const double &scalarValue
)
{
    mulElements<0>(*this, *this, scalarValue);
}


template <class... Args>
inline void Foam::CoupledVector<Args...>::operator/=
(
    const double &scalarValue
)
{
    divElements<0>(*this, *this, scalarValue);
}


// * * * * * * * * * * * * * * * Helper functions  * * * * * * * * * * * * * //

//- Helper recursive function to add two CoupledVectors. 
template <std::size_t Index, typename... Args>
typename std::enable_if<Index < sizeof...(Args), void>::type
addElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const Foam::CoupledVector<Args...>& rhs
) 
{
    result.template get<Index>() = lhs.template get<Index>() + rhs.template get<Index>();
    addElements<Index + 1>(result, lhs, rhs);
}


//- Overload for the base case. The template overload is
// ignored if the Index is equal to the size of the tuple.
template <std::size_t Index, typename... Args>
typename std::enable_if<Index == sizeof...(Args), void>::type
addElements
(
    Foam::CoupledVector<Args...>& result,
    const Foam::CoupledVector<Args...>& lhs,
    const Foam::CoupledVector<Args...>& rhs
) 
{
    return;
}


// Repeat for subtraction
template <std::size_t Index, typename... Args>
typename std::enable_if<Index == sizeof...(Args), void>::type
subElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const Foam::CoupledVector<Args...>& rhs
) 
{
    return; // Base case
}

template <std::size_t Index, typename... Args>
typename std::enable_if<Index < sizeof...(Args), void>::type
subElements
(
    Foam::CoupledVector<Args...>& result,
    const Foam::CoupledVector<Args...>& lhs,
    const Foam::CoupledVector<Args...>& rhs
) 
{
    result.template get<Index>() = lhs.template get<Index>() - rhs.template get<Index>();
    // Recurse to the next element 
    subElements<Index + 1>(result, lhs, rhs);
}


template <std::size_t Index, typename... Args>
typename std::enable_if<Index == sizeof...(Args), void>::type
mulElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const double& scalarValue
) 
{
    return; // Base case
}

template <std::size_t Index, typename... Args>
typename std::enable_if<Index < sizeof...(Args), void>::type
mulElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const double& scalarValue
) 
{
    result.template get<Index>() = lhs.template get<Index>() * scalarValue;
    // Recurse to the next element
    mulElements<Index + 1>(result, lhs, scalarValue); 
}

template <std::size_t Index, typename... Args>
typename std::enable_if<Index == sizeof...(Args), void>::type
divElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const double& scalarValue
) 
{
    return; // Base case
}

template <std::size_t Index, typename... Args>
typename std::enable_if<Index < sizeof...(Args), void>::type
divElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const double& scalarValue
) 
{
    result.template get<Index>() = lhs.template get<Index>() / scalarValue;
    // Recurse to the next element
    divElements<Index + 1>(result, lhs, scalarValue);
}



template<typename... Args>
inline Foam::Ostream& Foam::operator<<(Foam::Ostream& os, const Foam::CoupledVector<Args...>& vec)
{
    os << '(';
    printTuple(os, vec.v_);
    os << ')';
    return os;
}

//- Helper recursive function to print the CoupledVector components. 
template <std::size_t Index = 0, typename... Args>
typename std::enable_if<Index < sizeof...(Args), void>::type
printTuple(Foam::Ostream& os, const std::tuple<Args...>& tuple)
{   
    os << std::get<Index>(tuple);
    if (Index + 1 < sizeof...(Args)) 
        os << ' ';

    printTuple<Index + 1>(os, tuple);
}

//- Overload for the base case. The template overload is 
// ignored if the Index is equal to the size of the tuple.
template <std::size_t Index = 0, typename... Args>
typename std::enable_if<Index == sizeof...(Args), void>::type
printTuple(Foam::Ostream& os, const std::tuple<Args...>&)
{
    // Base case: end of recursion
    return;
}



// ************************************************************************* //
