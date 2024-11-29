#ifndef BlockVector_H
#define BlockVector_H

#include "CoupledVector.H"
#include "LocalBlock.H"
#include <vector>
#include "vector.H"
#include "scalarField.H"
#include "fvMatrix.H"
#include "lduAddressing.H"
#include "UList.H"
//#include "lduMatrix.H "

namespace Foam
{
template <class T>
class BlockMatrix
{
public:

    enum Coupling {u, v, w, p, t};

    // - List of LocalBlock objects
    std::vector<LocalBlock<T>> DiagBlockList;
    std::vector<LocalBlock<T>> LowerBlockList;
    std::vector<LocalBlock<T>> UpperBlockList;

    // - Global ldu addressing
    std::vector<label> globalLowerAddr;
    std::vector<label> globalUpperAddr;
    scalarField GlobalDiag;
    scalarField GlobalLower;
    scalarField GlobalUpper;

    // - mesh ldu addressing
    labelUList lowerAddr;
    labelUList upperAddr;
    labelUList ownerStartAddr;

    // number of elements in each row/col
    std::vector<label> ElemCount;

    // - Construct from a list of components
    template <class... Args>
    inline BlockMatrix(const Args&... fvMat);

    template <class F>
    inline void insertCoupling(tmp<Foam::fvMatrix<F>> fvMat, Coupling a, Coupling b);

    // - Print methods
    inline void printDiagBlockList();
    inline void printLowerBlockList();
    inline void printUpperBlockList();

private:

    template <class... Args>
    inline void fillDiagBlockList(const Args&... fvMat);

    template <class... Args>
    inline void fillLowerBlockList(const Args&... fvMat);

    template <class... Args>
    inline void fillUpperBlockList(const Args&... fvMat);

    inline void countElem(labelUList &ownerStartAddr);

    inline void fillGlobalDiag();

    inline void fillGlobalLU();

};

}

#include "BlockMatrixI.H"

#endif