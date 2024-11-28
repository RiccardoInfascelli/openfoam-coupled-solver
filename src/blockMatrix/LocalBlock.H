#ifndef LOCALBLOCK_H
#define LOCALBLOCK_H

#include "CoupledVector.H"
#include "scalarField.H"

using namespace Foam;

template <class T>
class LocalBlock 
{
public:

    inline LocalBlock();
    inline void insertDiagElem(const scalarField & diag);
    inline void insertLowerElem(const scalarField & lower);
    inline void insertUpperElem(const scalarField & upper);

    inline void printDiag() const;
    inline void printLower() const;
    inline void printUpper() const;
    
    const int size = T::size;
    scalarField diag;
    scalarField lower;
    scalarField upper;
};

#include "LocalBlockI.H"

#endif