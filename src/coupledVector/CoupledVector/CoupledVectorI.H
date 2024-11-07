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

// Implementation of the recursive helper functions
template <std::size_t Index, typename... Args>
typename std::enable_if<Index == sizeof...(Args), void>::type
addElements
(
    Foam::CoupledVector<Args...>& result,
    const Foam::CoupledVector<Args...>& lhs,
    const Foam::CoupledVector<Args...>& rhs
) 
{
    // Base case: end of recursion
    return;
}

template <std::size_t Index, typename... Args>
typename std::enable_if<Index < sizeof...(Args), void>::type
addElements
(
    Foam::CoupledVector<Args...>& result, 
    const Foam::CoupledVector<Args...>& lhs, 
    const Foam::CoupledVector<Args...>& rhs
) 
{
    result.template get<Index>() = lhs.template get<Index>() + rhs.template get<Index>(); // Perform addition
    addElements<Index + 1>(result, lhs, rhs); // Recurse to the next element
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
    result.template get<Index>() = lhs.template get<Index>() - rhs.template get<Index>(); // Perform subtraction
    subElements<Index + 1>(result, lhs, rhs); // Recurse to the next element
}

// Implement similar for multiplication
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
    result.template get<Index>() = lhs.template get<Index>() * scalarValue; // Perform multiplication
    mulElements<Index + 1>(result, lhs, scalarValue); // Recurse to the next element
}

// Implement similar for division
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
    result.template get<Index>() = lhs.template get<Index>() / scalarValue; // Perform division
    divElements<Index + 1>(result, lhs, scalarValue); // Recurse to the next element
}

// Operator overloads
template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator+
(
    const Foam::CoupledVector<Args...>& rhs
)const 
{
    CoupledVector<Args...> result;
    addElements<0>(result, *this, rhs); // Call the recursive add function
    return result;
}

template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator-
(
    const Foam::CoupledVector<Args...>& rhs
)const 
{
    CoupledVector<Args...> result;
    subElements<0>(result, *this, rhs); // Call the recursive subtract function
    return result;
}

template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator*
(
    const double& scalarValue
)const 
{
    CoupledVector<Args...> result;
    mulElements<0>(result, *this, scalarValue); // Call the recursive multiply function
    return result;
}

template <typename... Args>
Foam::CoupledVector<Args...> Foam::CoupledVector<Args...>::operator/
(
    const double& scalarValue
)const 
{
    CoupledVector<Args...> result;
    divElements<0>(result, *this, scalarValue); // Call the recursive divide function
    return result;
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator+=
(
    const CoupledVector &rhs
)
{
    // Add elements from rhs to the current vector
    addElements<0>(*this, *this, rhs); // This modifies *this in place
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator-=
(
    const CoupledVector &rhs
)
{
    // Subtract elements from rhs from the current vector
    subElements<0>(*this, *this, rhs); // This modifies *this in place
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator*=
(
    const double &scalarValue
)
{
    // Multiply each element of the current vector by scalarValue
    mulElements<0>(*this, *this, scalarValue); // This modifies *this in place
}

template <class... Args>
inline void Foam::CoupledVector<Args...>::operator/=
(
    const double &scalarValue
)
{
    // Divide each element of the current vector by scalarValue
    divElements<0>(*this, *this, scalarValue); // This modifies *this in place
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
