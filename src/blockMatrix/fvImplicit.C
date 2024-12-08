#include "fvEquation.H"
#include "fvImplicit.H"
/*
template<class type>
fvEquation operator+
(
    const fvImplicit<type>& lhs, 
    const fvMatrix<type>& rhs
) 
{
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

*/