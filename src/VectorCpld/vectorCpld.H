#ifndef vectorCpld_H
#define vectorCpld_H

#include "scalar.H"
#include "VectorCpld.H"
#include "contiguous.H"

namespace Foam
{
    template <class... Args>
    using vectorCpld = VectorCpld<scalar, Args...> ;

    //- Data associated with vector2D type are contiguous
    // template <class... Args>
    // inline bool contiguous<vectorCpld<<Args...>>() { return true; }

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
