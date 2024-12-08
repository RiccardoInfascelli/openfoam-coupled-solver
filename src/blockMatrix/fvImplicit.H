#ifndef FVIMPLICIT_H
#define FVIMPLICIT_H

#include "fvMatrix.H"
#include "label.H"
#include "fvEquation.H"
#include "vector.H"

using namespace Foam;

class fvEquation;

template<class Type>
class fvImplicit : public fvMatrix<Type>
{
public:

    int Coupling;
    
    int coupling() const { return this->Coupling; };

    fvImplicit
    (
        const GeometricField<Type, fvPatchField, volMesh>& phi
    ) : fvMatrix<Type>(phi)
    {
        this->Coupling = 3;
    };

    fvImplicit(const Foam::tmp<Foam::fvMatrix<Type>>& matrix)
    : fvMatrix<Type>(matrix)
    {
        this->Coupling = 3;
    }


};
/*
template<class Type>
fvEquation operator+
(
    const fvImplicit<Type>& lhs, 
    const fvMatrix<Type>& rhs
);

template<class Type>
fvEquation operator+
(
    const fvMatrix<Type>& lhs, 
    const fvImplicit<Type>& rhs
);

template<class Type>
fvEquation operator+
(
    const fvImplicit<Type>& lhs, 
    const fvImplicit<Type>& rhs
);
*/


#endif