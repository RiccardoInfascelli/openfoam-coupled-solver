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
    
    // - Local LDU addressing
    scalarField diag;
    scalarField lower;
    scalarField upper;
    std::vector<label> localLowerAddr;
    std::vector<label> localUpperAddr;

    List<Pair<int>> couplingList;

    // - Default constructor
    inline LocalBlock();

    // - Check if the coupling between the fields is already present.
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