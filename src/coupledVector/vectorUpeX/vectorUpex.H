#ifndef vectorUpex_H
#define vectorUpex_H

#include "variant"
#include "scalar.H"
#include "vector.H"
#include "CoupledVector.H"
#include "VectorN.H"

namespace Foam {

class VectorUpex : public CoupledVector<vector, scalar, scalar, scalarList>
{
public:
    using CoupledVector<vector, scalar, scalar, scalarList>::CoupledVector;

/*
    // Access operators
    std::variant<Foam::Vector<double>&, double&, double&, scalarList> operator[](const direction i);
    const std::variant<Foam::Vector<double>&, double&, double&, scalarList> operator[](const direction i) const;
*/

    // Access methods for velocity components
    scalar x() const;
    scalar y() const;
    scalar z() const;
    scalar p() const;
    scalar e() const;
    scalarList c() const;

    // Flatten
    auto flatten() const;
};

} // End namespace Foam

#include "vectorUpexI.H"
#endif
