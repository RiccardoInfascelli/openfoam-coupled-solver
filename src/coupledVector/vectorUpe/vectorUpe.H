#ifndef vectorUpe_H
#define vectorUpe_H

#include "variant"
#include "scalar.H"
#include "vector.H"
#include "CoupledVector.H"
#include "VectorN.H"

namespace Foam {

class VectorUpe : public CoupledVector<vector, scalar, scalar>
{
public:
    using CoupledVector<vector, scalar, scalar>::CoupledVector;

/*
    // Access operators
    std::variant<Foam::Vector<double>&, double&, double&> operator[](const direction i);
    const std::variant<Foam::Vector<double>&, double&, double&> operator[](const direction i) const;
*/

    // Access methods for velocity components
    scalar x() const;
    scalar y() const;
    scalar z() const;
    scalar p() const;
    scalar e() const;

    // Flatten
    auto flatten() const;
};

} // End namespace Foam

#include "vectorUpeI.H"
#endif
