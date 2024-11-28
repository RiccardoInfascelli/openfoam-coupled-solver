#ifndef vectorUp_H
#define vectorUp_H

#include "variant"
#include "scalar.H"
#include "vector.H"
#include "CoupledVector.H"
#include "VectorN.H"

namespace Foam {

class VectorUp : public CoupledVector<vector, scalar>
{
public:
    using CoupledVector<vector, scalar>::CoupledVector;

    static constexpr int size = 4;
/*
    // Access operators
    std::variant<Foam::Vector<double>&, double&> operator[](const direction i);
    const std::variant<Foam::Vector<double>&, double&> operator[](const direction i) const;
*/

    // Access methods for velocity components
    scalar x() const;
    scalar y() const;
    scalar z() const;
    scalar p() const;

    // Flatten
    auto flatten() const;
};

} // End namespace Foam

#include "vectorUpI.H"
#endif
