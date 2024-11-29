#include "BlockMatrix.H"

template<class T>
template<class... Args>
inline Foam::BlockMatrix<T>::BlockMatrix(const Args&...  fvMat) 
:
    ownerStartAddr{std::get<0>(std::tie(fvMat...)).ref().lduAddr().ownerStartAddr()},
    lowerAddr{std::get<0>(std::tie(fvMat...)).ref().lduAddr().lowerAddr()},
    upperAddr{std::get<0>(std::tie(fvMat...)).ref().lduAddr().upperAddr()}
{
    Info << "lower mesh address " << lowerAddr << endl;
    Info << "upper mesh address " << upperAddr << endl;
    countElem(ownerStartAddr);

    // Fill the LocalBlock objects
    fillDiagBlockList(fvMat...);
    fillLowerBlockList(fvMat...);
    fillUpperBlockList(fvMat...);

    // Fill the global ldu 
    fillGlobalDiag();
    fillGlobalLU();

}

template <class T>
template <class... Args>
inline void Foam::BlockMatrix<T>::fillDiagBlockList(const Args &...fvMat)
{
    int diag_size = ((fvMat.ref().diag().size()), ...);
    Info << "Diag size" << diag_size << endl;
    for (int i = 0; i < diag_size; i++)
    {
        scalarField diag_loc;
        LocalBlock<T> newBlock;
        ((diag_loc.append(fvMat.ref().diag()[i])), ...);
        newBlock.insertDiagElem(diag_loc);
        DiagBlockList.emplace_back(newBlock);
    }
}

template <class T>
template <class... Args>
inline void Foam::BlockMatrix<T>::fillLowerBlockList(const Args &...fvMat)
{
    int lower_size = ((fvMat.ref().lower().size()), ...);
    Info << lower_size << endl;
    for (int i = 0; i < lower_size; i++)
    {
        scalarField lower_loc;
        LocalBlock<T> newBlock;
        ((lower_loc.append(fvMat.ref().lower()[i])), ...);
        newBlock.insertDiagElem(lower_loc);
        LowerBlockList.emplace_back(newBlock);
    }
}

template <class T>
template <class... Args>
inline void Foam::BlockMatrix<T>::fillUpperBlockList(const Args &...fvMat)
{
    int upper_size = ((fvMat.ref().upper().size()), ...);
    Info << upper_size<< endl;
    for (int i = 0; i < upper_size; i++)
    {
        scalarField upper_loc;
        LocalBlock<T> newBlock;
        ((upper_loc.append(fvMat.ref().upper()[i])), ...);
        newBlock.insertDiagElem(upper_loc);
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
    Info << "Global Diag" << endl;
    Info << "----------------" << endl;
    Info << GlobalDiag << endl;
} 

template <class T>
inline void Foam::BlockMatrix<T>::fillGlobalLU()
{
    int offset = 0;
    for (int k = 0; k < ElemCount.size() - 1; k++)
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


    Info << "Global Upper" << endl;
    Info << "----------------" << endl;
    Info << GlobalUpper << endl;

    Info << "Global Lower" << endl;
    Info << "----------------" << endl;
    Info << GlobalLower << endl;

    Info << "Global Lower Address" << endl;
    Info << "----------------" << endl;
    for (int i = 0; i < globalLowerAddr.size(); i++)
    {
        Info << globalLowerAddr[i] << " ";
    }
    Info << endl;

    Info << "Global Upper Address" << endl;
    Info << "----------------" << endl;
    for (int i = 0; i < globalUpperAddr.size(); i++)
    {
        Info << globalUpperAddr[i] << " ";
    }
    Info << endl;
}

template <class T>
inline void Foam::BlockMatrix<T>::countElem(labelUList &ownerStartAddr)
{
    Info << "Owner Start Address" << endl;
    Info << "----------------" << endl;
    Info << ownerStartAddr<< endl;
    ElemCount.resize(ownerStartAddr.size() - 1);
    
    for (int i = 0; i < ownerStartAddr.size() - 1; i++)
    {
        ElemCount[i] = ownerStartAddr[i + 1] - ownerStartAddr[i];
    }

    Info << "Elem Count" << endl;
    for (auto i : ElemCount)
    {
        Info << i << " " << endl;
    }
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
        Info << endl;
        Info << endl;
    }
}

template<class T>
template<class F>
inline void Foam::BlockMatrix<T>::insertCoupling(tmp<Foam::fvMatrix<F>> fvMat, Coupling a, Coupling b)
{
    // filling the upper elements
    if (a < b)
    {
        for (int i = 0; i < fvMat.ref().diag().size(); i++)
        {
            if (DiagBlockList[i].checkCoupling(a, b))
            {
                scalarField upper_loc;
                for (int j = 0; j < 3; j++)
                {
                    upper_loc.append(/*fvMat.ref().upper([i])*/0);
                }
                DiagBlockList[i].insertUpperElem(upper_loc);
            }
            else
            {
                scalarField upper_loc;
                for (int j = 0; j < 3; j++)
                {
                    upper_loc.append(0);
                    DiagBlockList[i].localUpperAddr.emplace_back(b);
                    DiagBlockList[i].localLowerAddr.emplace_back(j);
                }
                DiagBlockList[i].insertUpperElem(upper_loc);
                DiagBlockList[i].couplingList.append(Pair<int>(a, b));
            }
        }

    }
    
    // filling the lower elements
    else
    {
        for (int i = 0; i < fvMat.ref().diag().size(); i++)
        {
           if (DiagBlockList[i].checkCoupling(a, b))
            {
                scalarField lower_loc;
                for (int j = 0; j < 3; j++)
                {
                    lower_loc.append(/*fvMat.ref().lower([i])*/ 0);
                }
                DiagBlockList[i].insertLowerElem(lower_loc);
            }
            else
            {
                scalarField lower_loc;
                for (int j = 0; j < 3; j++)
                {
                    lower_loc.append(0);
                    DiagBlockList[i].localUpperAddr.emplace_back(a);
                    DiagBlockList[i].localLowerAddr.emplace_back(j);
                }
                DiagBlockList[i].insertLowerElem(lower_loc);
                DiagBlockList[i].couplingList.append(Pair<int>(a, b));
            }
        }
    }
}