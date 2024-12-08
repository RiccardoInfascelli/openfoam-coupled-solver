#ifndef BLOCKMATRIX_H
#define BLOCKMATRIX_H

#include "fvEquation.H"
#include "LocalBlock.H"
#include <vector>
#include <memory>

template <class T>
class BlockMatrix
{
public:

    std::vector<std::unique_ptr<fvEquation>> equations;

    std::vector<LocalBlock<T>> DiagBlocks;
    std::vector<LocalBlock<T>> LowerBlocks;
    std::vector<LocalBlock<T>> UpperBlocks;

    std::vector<double> GlobalDiag;
    std::vector<double> GlobalLower;
    std::vector<double> GlobalUpper;

    std::vector<double> lowerAddr;
    std::vector<double> upperAddr;
    std::vector<double> ownerStartAddr;

    
    template <class... Args>
    inline BlockMatrix(Args&&... args);   

    inline void insertEquation(fvEquation& eq);

    inline void assemble();
    
};

#include "BlockMatrixI.H"

#endif