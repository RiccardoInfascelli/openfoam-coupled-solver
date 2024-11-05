#ifndef coupledVector_H
#define coupledVector_H

#include "scalar.H"
#include "CoupledVector.H"
#include "contiguous.H"
#include "vector.H"

namespace Foam
{

    typedef CoupledVector<vector, double> VectorUP;
    typedef CoupledVector<vector, double, double> VectorUPE;
    typedef CoupledVector<vector, List<double>> VectorGen;

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
