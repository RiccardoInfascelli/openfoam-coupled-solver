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

namespace Foam
{
    template <class T>
    class BlockMatrix
    {
    public:

        template <class... Args>
        inline BlockMatrix(const Args&... fvMat);

        inline void printDiagBlockList();
        inline void printLowerBlockList();
        inline void printUpperBlockList();

        std::vector<LocalBlock<T>> DiagBlockList;
        std::vector<LocalBlock<T>> LowerBlockList;
        std::vector<LocalBlock<T>> UpperBlockList;


        scalarField GlobalDiag;
        scalarField GlobalLower;
        scalarField GlobalUpper;

        labelUList ownerStartAddr;

        inline void countElem(labelUList &ownerStartAddr);
     
        inline void fillGlobalDiag();
        inline void fillGlobalLower();
        inline void fillGlobalUpper();

};
}

#include "BlockMatrixI.H"

#endif