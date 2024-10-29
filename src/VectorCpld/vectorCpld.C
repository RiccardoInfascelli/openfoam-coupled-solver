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

template <class... Args>
const char *const Foam::vectorCpld<Args...>::vsType::typeName = "vectorCpld";

// Define component names array if needed
// Uncomment and modify if you need specific component names
// template <class... Args>
// const char *const Foam::vectorCpld<Args...>::vsType::componentNames[] = {"x", "y", "z", "p"};

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::zero(
    Foam::vectorCpld<Args...>::uniform(0));

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::one(
    Foam::vectorCpld<Args...>::uniform(1));

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::max(
    Foam::vectorCpld<Args...>::uniform(vGreat));

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::min(
    Foam::vectorCpld<Args...>::uniform(-vGreat));

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::rootMax(
    Foam::vectorCpld<Args...>::uniform(rootVGreat));

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::rootMin(
    Foam::vectorCpld<Args...>::uniform(-rootVGreat));

template <class... Args>
const Foam::vectorCpld<Args...> Foam::vectorCpld<Args...>::vsType::nan(
    Foam::vectorCpld<Args...>::uniform(NaN));

// ************************************************************************* //
