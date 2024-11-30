#include "BlockMatrix.H"
template<class T>
template<class... Args>
inline Foam::BlockMatrix<T>::BlockMatrix(const Args&...  fvMat) 
:
    // Initiliazes the arguments by storing the arguments in the parameter pack
    // in a tuple and then initializing the variables with accessing first element of the tuple.
    ownerStartAddr{std::get<0>(std::tie(fvMat...)).lduAddr().ownerStartAddr()},
    lowerAddr{std::get<0>(std::tie(fvMat...)).lduAddr().lowerAddr()},
    upperAddr{std::get<0>(std::tie(fvMat...)).lduAddr().upperAddr()},
    diag_size(std::get<0>(std::tie(fvMat...)).diag().size()),
    lower_size(std::get<0>(std::tie(fvMat...)).lower().size()),
    upper_size(std::get<0>(std::tie(fvMat...)).upper().size())
{
    Info << "lower mesh address   " << lowerAddr << endl;
    Info << "upper mesh address   " << upperAddr << endl;
    countElem(ownerStartAddr);
    Info << "Owner Start Address: " << ownerStartAddr <<endl;
    Info << "Element Count: " ;
    for (auto i : ElemCount)
    {
        Info << i << " ";
    }
    Info << endl;

    fillDiagBlockList(fvMat...);
    fillLowerBlockList(fvMat...);
    fillUpperBlockList(fvMat...);

    // assembly method
    fillGlobalDiag();
    fillGlobalLU(); 
}


template <class T>
template <class... Args>
inline void Foam::BlockMatrix<T>::fillDiagBlockList(const Args &...fvMat)
{
    for (size_t i = 0; i < diag_size; i++)
    {
        LocalBlock<T> newBlock;
        for (auto mat : {fvMat...})
        {
            newBlock.diag.append(mat.diag()[i]);
        }
        DiagBlockList.emplace_back(newBlock);
    }
}


template <class T>
template <class... Args>
inline void Foam::BlockMatrix<T>::fillLowerBlockList(const Args &...fvMat)
{
    for (size_t i = 0; i < lower_size; i++)
    {
        LocalBlock<T> newBlock;
        for (auto mat : {fvMat...})
        {
            newBlock.diag.append(mat.lower()[i]);
        }
        LowerBlockList.emplace_back(newBlock);
    }
}


template <class T>
template <class... Args>
inline void Foam::BlockMatrix<T>::fillUpperBlockList(const Args &...fvMat)
{
    for (size_t i = 0; i < upper_size; i++)
    {
        LocalBlock<T> newBlock;
        for (auto mat : {fvMat...})
        {
            newBlock.diag.append(mat.upper()[i]);
        }
        UpperBlockList.emplace_back(newBlock);
    }
}

template <class T>
inline void Foam::BlockMatrix<T>::fillGlobalDiag()
{
    for (auto i : DiagBlockList)
    {
        for (auto j : i.diag)
        {
            GlobalDiag.append(j);
        }
    }
} 

template <class T>
inline void Foam::BlockMatrix<T>::fillGlobalLU()
{
    int offset = 0;
    for (size_t k = 0; k < ElemCount.size() - 1; k++)
    {
        std::vector<label> v(ElemCount[k], 1);
        std::vector<label> w;
        for (int h = offset; h < offset + ElemCount[k]; h++)
        {
            w.emplace_back(upperAddr[h]);
        }

        for (int i = 0; i < T::size; i++)
        {
            std::vector<label> tmpLower;
            for (auto x : v)
            {
                tmpLower.emplace_back(x * T::size * k + i);
            }
            std::vector<label> tmpUpper;
            for (auto y : w)
            {
                tmpUpper.emplace_back(y * T::size + i);
            }

            // to fix data types
            globalLowerAddr.insert(globalLowerAddr.end(), tmpLower.begin(), tmpLower.end());
            globalUpperAddr.insert(globalUpperAddr.end(), tmpUpper.begin(), tmpUpper.end());

            for (int j = 0; j < ElemCount[k]; j++)
            {
                GlobalUpper.append(UpperBlockList[offset + j].diag[i]);
                GlobalLower.append(LowerBlockList[offset + j].diag[i]);
            }
        }
        offset += ElemCount[k];
    }
}

template <class T>
inline void Foam::BlockMatrix<T>::countElem(labelUList &ownerStartAddr)
{
    ElemCount.resize(ownerStartAddr.size() - 1);
    
    for (auto i = 0; i < ownerStartAddr.size() - 1; i++)
    {
        ElemCount[i] = ownerStartAddr[i + 1] - ownerStartAddr[i];
    }
}


template <class T>
template <class F>
inline void Foam::BlockMatrix<T>::insertCoupling
(
    tmp<Foam::fvMatrix<F>> fvMat, 
    Coupling a, 
    Coupling b
)
{
    auto processBlockList = [&](auto &blockList, bool isUpper)
    {
        for (auto &block : blockList)
        {
            bool coupling = block.checkCoupling(a, b);
            for (int j = 0; j < 3; ++j)
            {
                if (isUpper)
                    block.upper.append(0);
                else
                    block.lower.append(0);

                if (!coupling)
                {
                    block.localUpperAddr.emplace_back(isUpper ? b : a);
                    block.localLowerAddr.emplace_back(j);

                    block.couplingList.append(Pair<int>(a, b));
                }
            }
        }
    };

    processBlockList(DiagBlockList, a < b);
    processBlockList(LowerBlockList, a < b);
    processBlockList(UpperBlockList, a < b);
}


template<class T>
inline void Foam::BlockMatrix<T>::printDiagBlockList()
{
    Info << "Diagonal Blocks" << endl;
    Info << "----------------" << endl;
    for (auto i : DiagBlockList)
    {
        i.printDiag();
        i.printUpper();
        i.printLower();
        Info << endl;
        Info << endl;
    }
}

template<class T>
inline void Foam::BlockMatrix<T>::printLowerBlockList()
{
    Info << "Lower Blocks" << endl;
    Info << "----------------" << endl;
    for (auto i : LowerBlockList)
    {
        i.printDiag();
        i.printUpper();
        i.printLower();
        Info << endl;
        Info << endl;
    }
}

template<class T>
inline void Foam::BlockMatrix<T>::printUpperBlockList()
{
    Info << "Upper Blocks" << endl;
    Info << "----------------" << endl;
    for (auto i : UpperBlockList)
    {
        i.printDiag();
        i.printUpper();
        i.printLower();
        Info << endl;
        Info << endl;
    }
}
template <class T>
inline void Foam::BlockMatrix<T>::printGlobalDiag()
{
    Info << "Global Diagonal" << endl;
    Info << "----------------" << endl;
    for (auto i : GlobalDiag)
    {
        Info << i << " ";
    }
    Info << endl;
    Info << endl;
}

template <class T>
inline void Foam::BlockMatrix<T>::printGlobalLower()
{
    Info << "Global Lower" << endl;
    Info << "----------------" << endl;
    for (auto i : GlobalLower)
    {
        Info << i << " ";
    }
    Info << endl;
    Info << endl;
}

template <class T>
inline void Foam::BlockMatrix<T>::printGlobalUpper()
{
    Info << "Global Upper" << endl;
    Info << "----------------" << endl;
    for (auto i : GlobalUpper)
    {
        Info << i << " ";
    }
    Info << endl;
    Info << endl;
}

template <class T>
inline void Foam::BlockMatrix<T>::printLduAddressing()
{
    Info << "Global Lower Addressing" << endl;
    Info << "----------------" << endl;
    for (auto i : globalLowerAddr)
    {
        Info << i << " ";
    }
    Info << endl;
    Info << endl;

    Info << "Global Upper Addressing" << endl;
    Info << "----------------" << endl;
    for (auto i : globalUpperAddr)
    {
        Info << i << " ";
    }
    Info << endl;
    Info << endl;
}

