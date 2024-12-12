#include "BlockMatrix.H"
template <class Type>
template <class... Args>
BlockMatrix<Type>::BlockMatrix(const Args... args)
: 
LduMatrix<Type, scalar, scalar>(std::get<0>(std::tuple<Args...>(args...)).terms[0].lduM->mesh())
{
    
    fillDiagBlock(args...);
    fillUpperBlock(args...);
    fillLowerBlock(args...);
    for (auto i : startUpperBlock)
    {
        Info << i << endl;
    }

    Info << "Addressing:" << endl;
    for (int i = 0; i < nRow.size(); i++)
        Info << "R: " << nRow[i] << "C: " << nCol[i]  << endl;

}

template <class Type>
template <class... Args>
inline void BlockMatrix<Type>::fillDiagBlock(const Args... args)
{
    int i = 0;
    int row = 0;
    for (int k = 0; k < this->diag().size(); k++)
    {
        // Assuming everything is in the correct order.
        startDiagBlock.emplace_back(i);
        for(auto eq : {args...})
        {
            for (auto term : eq.terms)
            {
                diagBlocks.emplace_back(term.lduM->diag()[k]);
                i++;
            }      
        }
    }
}

template <class Type>
template <class... Args>
inline void BlockMatrix<Type>::fillUpperBlock(const Args... args)
{
    int i = 0;
    int row = 0;
    for (int k = 0; k < this->upper().size(); k++)
    {
        // Assuming everything is in the correct order.
        row = 0;
        startUpperBlock.emplace_back(i);
        for(auto eq : {args...})
        {
            for (auto term : eq.terms)
            {
                upperBlocks.emplace_back(term.lduM->upper()[k]);
                nRow.emplace_back(row);
                nCol.emplace_back(term.Coupling == -1 ? row : term.Coupling);
                i++;
            }      
            row++;
        }
    }
}

template <class Type>
template <class... Args>
inline void BlockMatrix<Type>::fillLowerBlock(const Args... args)
{
    int i = 0;
    for (int k = 0; k < this->lower().size(); k++)
    {
        // Assuming everything is in the correct order.
        startLowerBlock.emplace_back(i);
        for(auto eq : {args...})
        {
            for (auto term : eq.terms)
            {
                lowerBlocks.emplace_back(term.lduM->lower()[k]);
                i++;
            }      
        }
    }
}
