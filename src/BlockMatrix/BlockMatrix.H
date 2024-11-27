#ifndef BlockVector_H
#define BlockVector_H

#include "CoupledVector.H"
#include "LocalBlock.H"
#include <vector>
#include "vector.H"
#include "scalarField.H"
#include "fvMatrix.H"

namespace Foam
{
    template <class T>
    class BlockMatrix
    {
    public:
        template <class... Args>
        inline BlockMatrix(const Args&... fvMat);


        std::vector<LocalBlock<T>> BlockList;

    };
}

#include "BlockMatrixI.H"

#endif