#include "BlockMatrix.H"

template<class T>
template<class... Args>
BlockMatrix<T>::BlockMatrix(const Args &... fvMat)
{
    for (int i = 0; i < diag_size; i++)
    {
        scalarField diag_loc;
        {diag_loc.append(fvMat.diag()[i]), ...};
    }
}