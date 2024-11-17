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

#ifndef vectorUpexI_H
#define vectorUpexI_H

/*
   template<>
   auto& CoupledVector<vector, scalar, scalar, scalarList>::VectorUpex::operator[](const label i) {
        if (i == 0) {
            return v_.get<0>(v_); // vector
        } else if (i == 1) {
            return v_.get<1>(v_); // scalar
        } else if (i = 2) {
            return v_.get<2>(v_); // scalar
        } else {
            static_assert(i < SIZE, "Index out of bounds");
        }
    }

   template<>
    const auto& CoupledVector<vector, scalar, scalar>::VectorUpex::operator[](const label i) const {
        if (i == 0) {
            return v_.get<0>(v_);
        } else if (i == 1) {
            return v_.get<1>(v_);
        } else if (i = 2) {
            return v_.get<2>(v_);
        } else {
            static_assert(i < SIZE, "Index out of bounds");
        }
    }
*/
inline Foam::scalar Foam::VectorUpex::x() const
{
    return std::get<0>(this->v_).x();
}

inline Foam::scalar Foam::VectorUpex::y() const
{
    return std::get<0>(this->v_).y();
}

inline Foam::scalar Foam::VectorUpex::z() const
{
    return std::get<0>(this->v_).z();
}

inline Foam::scalar Foam::VectorUpex::p() const
{
    return std::get<1>(this->v_);
}

inline Foam::scalar Foam::VectorUpex::e() const
{
    return std::get<2>(this->v_);
}

inline Foam::scalarList Foam::VectorUpex::c() const
{
    return std::get<3>(this->v_);
}


// * * * * * * * * * * * * * * * Flattening * * * * * * * * * * * * * //

// flatten the CoupledVector<Foam::vector, Foam::scalar> into a VectorN<[scalar, scalar, scalar, scalar, scalar, scalarList], 6> object:
//
// Problem: we don't know the size of the scalarList at compile time, so we can't use a fixed-size VectorN
// Maybe we have a maximum size for the scalarList, so we can use a VectorN<scalar, 5 + MAX_SIZE> object
// with padding for the unused elements.
//
inline auto Foam::VectorUpex::flatten() const
{
    const scalarList& list = std::get<3>(v_);
    const label totalSize = 5 + list.size(); // 3(vector) + p + e + x(scalars)

    VectorN<scalar, totalSize> result(0.0); // Initialize all to zero

    // Set the first 5 fixed components
    result.get(0) = x();
    result.get(1) = y();
    result.get(2) = z();
    result.get(3) = p();
    result.get(4) = e();

    // Set the species components
    for(label i = 0; i < list.size(); i++)
    {
        result.get(5 + i) = list[i];
    }

    return result;
}

// ************************************************************************* //

#endif
