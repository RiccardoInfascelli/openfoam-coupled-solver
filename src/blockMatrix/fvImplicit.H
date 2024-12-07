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
};

template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvMatrix<type>& rhs
) 
{
    // dealing with this
    return fvEquation(lhs, lhs.coupling(), rhs, -1);
}

template<class type>
fvEquation operator+
(
    const fvMatrix<type>& lhs, 
    const fvImplicit<type>& rhs
) 
{
    return fvEquation(lhs, -1,rhs, rhs.coupling());
}

template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvImplicit<type>& rhs
) 
{
    return fvEquation(lhs, lhs.coupling(), rhs, rhs.coupling());
}



#endif