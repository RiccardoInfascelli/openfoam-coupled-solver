#ifndef PLUS_OP_H
#define PLUS_OP_H

#include "fvEquation.H"
#include "fvImplicit.H"
#include "fvMatrix.H"

namespace Foam
{

template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvMatrix<type>& rhs
) 
{
    fvTerm term1(lhs, lhs.coupling());
    fvTerm term2(rhs, -1);
    
    return fvEquation(term1, term2);
}

template<class type>
fvEquation operator+
(
    const fvMatrix<type>& lhs, 
    const fvImplicit<type>& rhs
) 
{
    fvTerm term1(lhs, -1);
    fvTerm term2(rhs, rhs.coupling());

    return fvEquation(term1, term2);
}

template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvImplicit<type>& rhs
) 
{
    fvTerm term1(lhs, lhs.coupling());
    fvTerm term2(rhs, rhs.coupling());
    return fvEquation(term1, term2);
}
};
#endif