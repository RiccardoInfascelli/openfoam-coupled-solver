#ifndef BLOCKMATRIX_H
#define BLOCKMATRIX_H

#include "VectorN.H"
#include  "fvEquation.H"
#include "fvMatrix.H"
#include "fvImplicit.H"
#include "LduMatrix.H"
#include <vector>

using namespace Foam;

template <class Type>
class BlockMatrix : public LduMatrix<Type, scalar, scalar>
{
public:

    std::vector<label> diagBlocks;
    std::vector<label> upperBlocks;
    std::vector<label> lowerBlocks;
    std::vector<label> startDiagBlock;
    std::vector<label> startUpperBlock;
    std::vector<label> startLowerBlock;
    std::vector<label> nRow;
    std::vector<label> nCol;

    template <class... Args>
    BlockMatrix(const Args... args);



private:
    
    template <class... Args>
    void fillDiagBlock(const Args... args);

    template <class... Args>
    void fillUpperBlock(const Args... args);

    template <class... Args>
    void fillLowerBlock(const Args... args);
    
};

#include "BlockMatrixI.H"
#endif