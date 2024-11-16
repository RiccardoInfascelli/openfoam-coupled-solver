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

#ifndef vectorUpeI_H
#define vectorUpeI_H

/*
   template<>
   auto& CoupledVector<vector, scalar>::VectorUpe::operator[](const label i) {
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
    const auto& CoupledVector<vector, scalar>::VectorUpe::operator[](const label i) const {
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
inline Foam::scalar Foam::VectorUpe::x() const
{
    return std::get<0>(this->v_).x();
}

inline Foam::scalar Foam::VectorUpe::y() const
{
    return std::get<0>(this->v_).y();
}

inline Foam::scalar Foam::VectorUpe::z() const
{
    return std::get<0>(this->v_).z();
}

inline Foam::scalar Foam::VectorUpe::p() const
{
    return std::get<1>(this->v_);
}

inline Foam::scalar Foam::VectorUpe::e() const
{
    return std::get<2>(this->v_);
}

// * * * * * * * * * * * * * * * Flattening * * * * * * * * * * * * * //

// flatten the CoupledVector<Foam::vector, Foam::scalar> into a VectorN<scalar, 5> object:
inline auto Foam::VectorUpe::flatten() const
{
    return VectorN<scalar, 5>(x(), y(), z(), p(), e());
}

// ************************************************************************* //

#endif
