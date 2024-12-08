#ifndef FVEQUATION_H
#define FVEQUATION_H

#include "fvMatrix.H"
#include "lduMatrix.H"

#include "tmp.H"

#include "scalarField.H"
#include "UList.H"
#include "fvTerm.H"
#include "fvImplicit.H"
#include <vector>

using namespace Foam;

class fvEquation
{
public:
    std::vector<fvTerm> terms;

    inline fvEquation() = default;

    inline fvEquation(const fvEquation& eq);

    inline fvEquation(fvTerm term1, fvTerm term2);

    inline fvEquation
    (
        const lduMatrix& lduAddr1, 
        int Coupling1,
        const lduMatrix& lduAddr2, 
        int Coupling2
    );

    template <class... Args>
    inline fvEquation(Args... args);

    inline void insertTerm(fvTerm term);

    inline void operator+(fvEquation eq);

    template <class Type>
    inline void operator+(const fvMatrix<Type> &fvM);

    template <class Type>
    inline void operator+(const tmp<fvMatrix<Type>>& fvM);

    template <class Type>
    inline void operator+(const fvImplicit<Type> &fvI);

    template <class Type>
    inline void operator+(const tmp<fvImplicit<Type>>& fvI);

     // Non-member overloads for RHS operations.
    template <class Type>
    friend fvEquation operator+
    (
        const fvMatrix<Type>& fvM, 
        fvEquation eq
    );

    template <class Type>
    friend fvEquation operator+
    (
        const tmp<fvMatrix<Type>>& fvM, 
        fvEquation eq
    );

    template <class Type>
    friend fvEquation operator+
    (
        const fvImplicit<Type>& fvI,
        fvEquation eq
    );

    template <class Type>
    friend fvEquation operator+
    (
        const tmp<fvImplicit<Type>>& fvI, 
        fvEquation eq
    );

    inline void printEquation();

};


template <class Type>
inline fvEquation operator+(const fvMatrix<Type> &fvM, fvEquation eq)
{
    return fvEquation();
}

template <class Type>
inline fvEquation operator+(const tmp<fvMatrix<Type>> &fvM, fvEquation eq)
{
    return fvEquation();
}

template <class Type>
inline fvEquation operator+(const fvImplicit<Type> &fvI, fvEquation eq)
{
    return fvEquation();
}



#include "fvEquationI.H"

#endif

