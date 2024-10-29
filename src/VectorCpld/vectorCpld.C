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
     vectorCpld of scalars.

 \*---------------------------------------------------------------------------*/

#include "vectorCpld.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

template <>
const char *const Foam::vectorCpld::vsType::typeName = "vectorCpld";

// template <>
// const char *const Foam::vectorCpld::vsType::componentNames[] = {"x", "y"};

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::vsType::zero(
    vectorCpld::uniform(0));

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::one(
    vectorCpld::uniform(1));

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::max(
    vectorCpld::uniform(vGreat));

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::min(
    vectorCpld::uniform(-vGreat));

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::rootMax(
    vectorCpld::uniform(rootVGreat));

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::rootMin(
    vectorCpld::uniform(-rootVGreat));

template <>
const Foam::vectorCpld Foam::vectorCpld::vsType::nan(
    vectorCpld::uniform(NaN));

// ************************************************************************* //
