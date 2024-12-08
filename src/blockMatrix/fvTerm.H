#ifndef FVTERM_H
#define FVTERM_H

#include "lduMatrix.H"
#include "lduAddressing.H"
#include "label.H"

using namespace Foam;

class fvTerm
{
public:
    const lduMatrix* lduM;

    int Coupling;

    // Constructor to accept a pointer to lduMatrix
    //fvTerm(const lduMatrix* lduM, int Coupling) : lduM(lduM), Coupling(Coupling) {}

    // Constructor that accepts a reference to lduMatrix and stores a pointer
    fvTerm(const lduMatrix& lduM, int Coupling) : lduM(&lduM), Coupling(Coupling) {}

    void printTerm()
    {
        Info << "Term: " << endl;
        Info << "Coupling: " << Coupling << endl;
        Info << "lduMatrix: " << lduM->lower()  << endl;
        
    }
};

#endif