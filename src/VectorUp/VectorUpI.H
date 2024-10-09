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

template<class Cmpt>
inline Foam::VectorUp<Cmpt>::VectorUp()
{}


template<class Cmpt>
inline Foam::VectorUp<Cmpt>::VectorUp(const Foam::zero)
:
    VectorUp::vsType(Zero)
{}


template<class Cmpt>
template<class Cmpt2>
inline Foam::VectorUp<Cmpt>::VectorUp
(
    const VectorUpSpace<VectorUp<Cmpt2>, Cmpt2, 4>& vs
)
:
    VectorUp::vsType(vs)
{}


template<class Cmpt>
inline Foam::VectorUp<Cmpt>::VectorUp
(
    const Cmpt& vx,
    const Cmpt& vy,
    const Cmpt& vz,
    const Cmpt& p
)
{
    this->v_[X] = vx;
    this->v_[Y] = vy;
    this->v_[Z] = vz;
    this->v_[P] = p;
}


template<class Cmpt>
inline Foam::VectorUp<Cmpt>::VectorUp(Istream& is)
:
    VectorUp::vsType(is)
{}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Cmpt>
inline const Cmpt& Foam::VectorUp<Cmpt>::x() const
{
    return this->v_[X];
}

template<class Cmpt>
inline const Cmpt& Foam::VectorUp<Cmpt>::y() const
{
    return this->v_[Y];
}

template<class Cmpt>
inline const Cmpt& Foam::VectorUp<Cmpt>::z() const
{
    return this->v_[Z];
}

template<class Cmpt>
inline const Cmpt& Foam::VectorUp<Cmpt>::p() const
{
    return this->v_[P];
}


template<class Cmpt>
inline Cmpt& Foam::VectorUp<Cmpt>::x()
{
    return this->v_[X];
}

template<class Cmpt>
inline Cmpt& Foam::VectorUp<Cmpt>::y()
{
    return this->v_[Y];
}

template<class Cmpt>
inline Cmpt& Foam::VectorUp<Cmpt>::z()
{
    return this->v_[Z];
}

template<class Cmpt>
inline Cmpt& Foam::VectorUp<Cmpt>::p()
{
    return this->v_[P];
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Cmpt>
inline const Foam::VectorUp<Cmpt>& Foam::VectorUp<Cmpt>::centre
(
    const Foam::List<VectorUp<Cmpt>>&
)const
{
    return *this;
}


// * * * * * * * * * * * * * * * Global Operators  * * * * * * * * * * * * * //

namespace Foam
{

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

//- Dummy innerProduct for scalar to allow the construction of vtables for
//  virtual member functions involving the inner-products of fields
//  for which a "NotImplemented" specialisation for scalar is provided.
template<class Cmpt>
class innerProduct<VectorUp<Cmpt>, scalar>
{
public:

    typedef scalar type;
};


template<class Cmpt>
inline typename innerProduct<VectorUp<Cmpt>, VectorUp<Cmpt>>::type
operator&(const VectorUp<Cmpt>& v1, const VectorUp<Cmpt>& v2)
{
    return Cmpt(v1.x()*v2.x() + v1.y()*v2.y() + v1.z()*v2.z());
}


template<class Cmpt>
inline VectorUp<Cmpt> operator^(const VectorUp<Cmpt>& v1, const VectorUp<Cmpt>& v2)
{
    return VectorUp<Cmpt>
    (
        (v1.y()*v2.z() - v1.z()*v2.y()),
        (v1.z()*v2.x() - v1.x()*v2.z()),
        (v1.x()*v2.y() - v1.y()*v2.x())
    );
}


// * * * * * * * * * * * * * * * Global Functions  * * * * * * * * * * * * * //

template<class Cmpt>
inline VectorUp<Cmpt> perpendicular(const VectorUp<Cmpt>& v)
{
    VectorUp<Cmpt> u(Zero);
    u[findMin(cmptMag(v))] = 1;
    return u ^ v;
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //
