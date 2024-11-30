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
#include "Coupling.H"

namespace Foam
{

template <class T>
class BlockMatrix
{
public:

    // - Matrix size
    const size_t diag_size;
    const size_t lower_size;
    const size_t upper_size;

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

    // - Mesh ldu addressing
    labelUList lowerAddr;
    labelUList upperAddr;
    labelUList ownerStartAddr;

    // Number of elements in each row/col
    std::vector<label> ElemCount;

    // - Construct from a list of components. It should take 
    //   a list of fvMatrices.
    template <class... Args>
    inline BlockMatrix(const Args&... fvMat);

    // - Insert the coupling between the fields.
    template <class F>
    inline void insertCoupling(tmp<Foam::fvMatrix<F>> fvMat, Coupling a, Coupling b);

    // - Print methods
    inline void printDiagBlockList();
    inline void printLowerBlockList();
    inline void printUpperBlockList();
    inline void printGlobalDiag();
    inline void printGlobalLower();
    inline void printGlobalUpper();
    inline void printLduAddressing();

private:

    // - Fill the blocks in the diagonal
    template <class... Args>
    inline void fillDiagBlockList(const Args&... fvMat);

    // - Fill the blocks in the lower
    template <class... Args>
    inline void fillLowerBlockList(const Args&... fvMat);

    // - Fill the blocks in the upper
    template <class... Args>
    inline void fillUpperBlockList(const Args&... fvMat);

    // - Count the number of elements in each row/col
    inline void countElem(labelUList &ownerStartAddr);

    // - Fill the global ldu addressing
    inline void fillGlobalDiag();
    inline void fillGlobalLU();

};

}

#include "BlockMatrixI.H"

#endif