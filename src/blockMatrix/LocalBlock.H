#ifndef LOCALBLOCK_H
#define LOCALBLOCK_H

#include "CoupledVector.H"
#include "scalarField.H"
#include "Pair.H"
#include "List.H"
#include <vector>


using namespace Foam;

template <class T>
class LocalBlock 
{
public:

    const int size = T::size;
    scalarField diag;
    scalarField lower;
    scalarField upper;
    std::vector<label> localLowerAddr;
    std::vector<label> localUpperAddr;

    List<Pair<int>> couplingList;

    inline LocalBlock();

    inline void insertDiagElem(const scalarField & diag);
    inline void insertLowerElem(const scalarField & lower);
    inline void insertUpperElem(const scalarField & upper);

    inline bool checkCoupling(int a, int b) const;

    inline void printDiag() const;
    inline void printLower() const;
    inline void printUpper() const;
    inline void printCouplingList() const;
    inline void printLocalLowerAddr() const;
    inline void printLocalUpperAddr() const;
    
   
};

#include "LocalBlockI.H"

#endif