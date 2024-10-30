/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     | Website:  https://openfoam.org
    \\  /    A nd           | Copyright (C) 2011-2023 OpenFOAM Foundation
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

Description
    Vector2D of scalars.

\*---------------------------------------------------------------------------*/

#include "vector4D.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

template<>
const char* const Foam::vector4D::vsType::typeName = "vector4D";

template<>
const char* const Foam::vector4D::vsType::componentNames[] = {"x", "y", "z", "p"};

template<>
const Foam::vector4D Foam::vector4D::vsType::vsType::zero
(
    vector4D::uniform(0)
);

template<>
const Foam::vector4D Foam::vector4D::vsType::one
(
    vector4D::uniform(1)
);

template<>
const Foam::vector4D Foam::vector4D::vsType::max
(
    vector4D::uniform(vGreat)
);

template<>
const Foam::vector4D Foam::vector4D::vsType::min
(
    vector4D::uniform(-vGreat)
);

template<>
const Foam::vector4D Foam::vector4D::vsType::rootMax
(
    vector4D::uniform(rootVGreat)
);

template<>
const Foam::vector4D Foam::vector4D::vsType::rootMin
(
    vector4D::uniform(-rootVGreat)
);

template<>
const Foam::vector4D Foam::vector4D::vsType::nan
(
    vector4D::uniform(NaN)
);


// ************************************************************************* //
