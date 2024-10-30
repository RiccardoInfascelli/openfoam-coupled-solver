#ifndef vectorCpld_H
#define vectorCpld_H

#include "scalar.H"
#include "VectorCpld.H"
#include "contiguous.H"

namespace Foam
{
    typedef VectorCpld<scalar> vectorCpld;

    //- Data associated with vector2D type are contiguous
    template <>
    inline bool contiguous<vectorCpld>() { return true; }

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
