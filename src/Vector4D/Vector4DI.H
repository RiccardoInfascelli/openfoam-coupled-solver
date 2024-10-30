/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2018 OpenFOAM Foundation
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

template<class Cmpt>
inline Foam::Vector4D<Cmpt>::Vector4D()
{}


template<class Cmpt>
inline Foam::Vector4D<Cmpt>::Vector4D(const Foam::zero)
:
    Vector4D::vsType(Zero)
{}


template<class Cmpt>
inline Foam::Vector4D<Cmpt>::Vector4D
(
    const VectorSpace<Vector4D<Cmpt>, Cmpt, 4>& vs
)
:
    Vector4D::vsType(vs)
{}


template<class Cmpt>
inline Foam::Vector4D<Cmpt>::Vector4D(const Cmpt& vx, const Cmpt& vy, const Cmpt& vz, const Cmpt& p)
{
    this->v_[X] = vx;
    this->v_[Y] = vy;
    this->v_[Z] = vz;
    this->v_[P] = p;
}


template<class Cmpt>
inline Foam::Vector4D<Cmpt>::Vector4D(Istream& is)
:
    Vector4D::vsType(is)
{}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Cmpt>
inline const Cmpt& Foam::Vector4D<Cmpt>::x() const
{
    return this->v_[X];
}

template<class Cmpt>
inline const Cmpt& Foam::Vector4D<Cmpt>::y() const
{
    return this->v_[Y];
}

template<class Cmpt>
inline const Cmpt& Foam::Vector4D<Cmpt>::z() const
{
    return this->v_[Z];
}

template<class Cmpt>
inline const Cmpt& Foam::Vector4D<Cmpt>::p() const
{
    return this->v_[P];
}


template<class Cmpt>
inline Cmpt& Foam::Vector4D<Cmpt>::x()
{
    return this->v_[X];
}

template<class Cmpt>
inline Cmpt& Foam::Vector4D<Cmpt>::y()
{
    return this->v_[Y];
}

template<class Cmpt>
inline Cmpt& Foam::Vector4D<Cmpt>::z()
{
    return this->v_[Z];
}

template<class Cmpt>
inline Cmpt& Foam::Vector4D<Cmpt>::p()
{
    return this->v_[P];
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// * * * * * * * * * * * * * * * Global Operators  * * * * * * * * * * * * * //

template<class Cmpt>
inline typename innerProduct<Vector4D<Cmpt>, Vector4D<Cmpt>>::type
operator&(const Vector4D<Cmpt>& v1, const Vector4D<Cmpt>& v2)
{
    return Cmpt(v1.x()*v2.x() + v1.y()*v2.y() +v1.z()*v2.z());
}


template<class Cmpt>
inline scalar Vector4D<Cmpt>::perp(const Vector4D<Cmpt>& b) const
{
    return x()*b.y()-y()*b.x();
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //
