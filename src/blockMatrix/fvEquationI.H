#include "fvEquation.H"

inline fvEquation::fvEquation(const fvEquation& eq)
{
    terms = eq.terms;
}


inline fvEquation::fvEquation(fvTerm term1, fvTerm term2)
{
    terms.emplace_back(term1);
    terms.emplace_back(term2);
}


inline fvEquation::fvEquation(const lduMatrix& lduAddr1, int Coupling1,const lduMatrix& lduAddr2, int Coupling2)
{
    terms.emplace_back(fvTerm(lduAddr1, Coupling1));
    terms.emplace_back(fvTerm(lduAddr2, Coupling2));
}


template <class... Args>
inline fvEquation::fvEquation(Args... args)
{
    (terms.emplace_back(fvTerm(args,0)), ...);
}


inline void fvEquation::insertTerm(fvTerm term)
{
    terms.emplace_back(term);
}

inline void fvEquation::operator+(fvEquation eq)
{
    for (auto term : eq.terms)
    {
        terms.emplace_back(term);
    }
}


template <class Type>
inline void fvEquation::operator+(const fvMatrix<Type> &fvM)
{
    terms.emplace_back(fvTerm(fvM, -1));
}


template <class Type>
inline void fvEquation::operator+(const tmp<fvMatrix<Type>>& fvM)
{
    terms.emplace_back(fvTerm(fvM().ref(), -1));
}


template <class Type>
inline void fvEquation::operator+(const fvImplicit<Type> &fvI)
{
    terms.emplace_back(fvTerm(fvI, fvI.coupling()));
}


template <class Type>
inline void fvEquation::operator+(const tmp<fvImplicit<Type>>& fvI)
{
    terms.emplace_back(fvTerm(fvI().ref(), fvI().ref().coupling()));
}


inline void fvEquation::printEquation()
{
    for (auto term : terms)
    {
        term.printTerm();
    }
}
