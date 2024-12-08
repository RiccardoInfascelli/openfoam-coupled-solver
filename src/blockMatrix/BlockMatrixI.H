#include "BlockMatrix.H"

template <class  T>
template <class... Args>
inline BlockMatrix<T>::BlockMatrix(Args&&... args)
{
    for (auto eq : {args...})
    {
        equations.emplace_back(std::make_unique<fvEquation>(eq));
    }
}

template <class T>
inline void BlockMatrix<T>::insertEquation(fvEquation& eq)
{
    equations.emplace_back(std::make_unique<fvEquation>(eq)); 
}

template <class T>
inline void BlockMatrix<T>::assemble()
{
    for (auto& eq : equations)
    {
        eq->printEquation();
    }
}