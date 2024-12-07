#ifndef FVIMPLICIT_H
#define FVIMPLICIT_H

#include "fvMatrix.H"
#include "fvEquation.H"
#include "label.H"

using namespace Foam;

class fvEquation;

template<class Type>
class fvImplicit : public fvMatrix<Type>
{
public:

    int Coupling;
    int coupling() { return this->Coupling; };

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

template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvMatrix<type>& rhs
);
template<class type>
fvEquation operator+
(
    const fvMatrix<type>& lhs, 
    const fvImplicit<type>& rhs
);

template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvImplicit<type>& rhs
);



#endif