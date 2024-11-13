#ifndef vectorUp_H
#define vectorUp_H

#include "CoupledVector.H"
#include "vectorUpI.H"

namespace Foam {
template<>
class CoupledVector<vector, scalar>::VectorUp {
    private:
        std::tuple<vector, scalar> v_;

    public:
        // Constructors
        using CoupledVector<vector, scalar>::CoupledVector;

        // * * * * * * * * * * * * * * * Access Operators  * * * * * * * * * * * * * //

        auto& operator[](const label i);
        const auto& operator[](const label i) const;

        // Access for velocity and pressure components
        scalar x() const;
        scalar y() const;
        scalar z() const;
        scalar p() const;

        // * * * * * * * * * * * * * * * Flattening  * * * * * * * * * * * * * //

        //vector field return type for Matteo's code


};

} // End namespace Foam
#endif
