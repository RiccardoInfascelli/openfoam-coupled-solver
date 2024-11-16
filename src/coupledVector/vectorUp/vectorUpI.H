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

/* Accesses we want:
    z[0] = vector
    z[1] = scalar

    z.x()
    z.y()
    z.z()
    z.p()
*/

#ifndef vectorUpI_H
#define vectorUpI_H

// * * * * * * * * * * * * * * * Access Operators * * * * * * * * * * * * * //
/*
inline std::variant<Foam::Vector<double>&, double&> Foam::VectorUp::operator[](const direction i)
{
    if (i == 0) {
        return std::get<0>(this->v_);
    }
    else if (i == 1) {
        return std::get<1>(this->v_);
    }
    else {
        FatalErrorInFunction
            << "Invalid component index " << i << " for vector access. Valid value is 0"
            << abort(FatalError);
    }
}

inline const std::variant<Foam::Vector<double>&, double&> Foam::VectorUp::operator[](const direction i) const
{
    if (i == 0) {
        return std::get<0>(this->v_);
    }
    else if (i == 1) {
        return std::get<1>(this->v_);
    }
    else {
        FatalErrorInFunction
            << "Invalid component index " << i << " for vector access. Valid value is 0"
            << abort(FatalError);
    }
}
*/

// * * * * * * * * * * * * * * * Component accesses * * * * * * * * * * * * * //
inline Foam::scalar Foam::VectorUp::x() const
{
    return std::get<0>(this->v_).x();
}

inline Foam::scalar Foam::VectorUp::y() const
{
    return std::get<0>(this->v_).y();
}

inline Foam::scalar Foam::VectorUp::z() const
{
    return std::get<0>(this->v_).z();
}

inline Foam::scalar Foam::VectorUp::p() const
{
    return std::get<1>(this->v_);
}

// * * * * * * * * * * * * * * * Flattening * * * * * * * * * * * * * //

// flatten the CoupledVector<Foam::vector, Foam::scalar> into a VectorN<scalar, 4> object:
inline auto Foam::VectorUp::flatten() const
{
    return VectorN<scalar, 4>(x(), y(), z(), p());
}

// ************************************************************************* //

#endif
