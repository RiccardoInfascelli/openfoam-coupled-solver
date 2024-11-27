#include "CoupledVector.H"
#include "LocalBlock.H"

template <class T>
class BlockMatrix
{
public:
    template <class... Args>
    BlockMatrix(const Args &... fvMat);


    std::vector<LocalBlock<T>>;




};