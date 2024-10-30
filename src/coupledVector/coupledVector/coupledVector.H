#ifndef coupledVector_H
#define coupledVector_H

#include "scalar.H"
#include "CoupledVector.H"
#include "contiguous.H"

namespace Foam
{

template <class... Args>
using coupledVector = CoupledVector<scalar, Args...> ;

//- Data associated with vector2D type are contiguous
// template <class... Args>
// inline bool contiguous<coupledVector<<Args...>>() { return true; }

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
