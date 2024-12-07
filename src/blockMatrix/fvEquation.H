#ifndef FVEQUATION_H
#define FVEQUATION_H

#include "fvMatrix.H"
#include "lduMatrix.H"
#include "fvImplicit.H"
#include "tmp.H"

#include "scalarField.H"
#include "UList.H"
#include "fvTerm.H"
#include "lduMatrix.H"

#include <vector>

class fvEquation
{
public:
    std::vector<fvTerm> terms;

    fvEquation(fvTerm term1, fvTerm term2)
    {
        terms.emplace_back(term1);
        terms.emplace_back(term2);
    }

    fvEquation(const lduMatrix& lduAddr1, int Coupling1,const lduMatrix& lduAddr2, int Coupling2)
    {
        terms.emplace_back(fvTerm(lduAddr1, Coupling1));
        terms.emplace_back(fvTerm(lduAddr2, Coupling2));
    }

    void insertTerm(fvTerm term)
    {
        terms.emplace_back(term);
    }

    void operator+(fvEquation eq)
    {
        for (auto term : eq.terms)
        {
            terms.emplace_back(term);
        }
    }

    template <class Type>
    void operator+(const fvMatrix<Type> &fvM)
    {
        terms.emplace_back(fvTerm(fvM, -1));
    }

    template <class Type>
    void operator+(const tmp<fvMatrix<Type>>& fvM)
    {
        terms.emplace_back(fvTerm(fvM().ref(), -1));
    }

    template <class Type>
    void operator+(const fvImplicit<Type> &fvI)
    {
        terms.emplace_back(fvTerm(fvI, fvI.coupling()));
    }

    template <class Type>
    void operator+(const tmp<fvImplicit<Type>>& fvI)
    {
        terms.emplace_back(fvTerm(fvI().ref(), fvI().ref().coupling()));
    }

    template <class Type>
     // Non-member overloads for RHS operations.
    friend fvEquation operator+(const fvMatrix<Type>& fvM, fvEquation eq)
    {
        eq.terms.emplace_back(fvTerm(fvM, -1));
        return eq;
    }

    template <class Type>
    friend fvEquation operator+(const tmp<fvMatrix<Type>>& fvM, fvEquation eq)
    {
        eq.terms.emplace_back(fvTerm(fvM().ref(), -1));
        return eq;
    }

    template <class Type>
    friend fvEquation operator+(const fvImplicit<Type>& fvI, fvEquation eq)
    {
        eq.terms.emplace_back(fvTerm(fvI, fvI.coupling()));
        return eq;
    }

    template <class Type>
    friend fvEquation operator+(const tmp<fvImplicit<Type>>& fvI, fvEquation eq)
    {
        eq.terms.emplace_back(fvTerm(fvI().ref(), fvI().ref().coupling()));
        return eq;
    }

};

#endif