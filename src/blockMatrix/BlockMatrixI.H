
template<class T>
template<class... Args>
inline Foam::BlockMatrix<T>::BlockMatrix(const Args&...  fvMat)
{
    int diag_size = ((fvMat.ref().diag().size()), ...);
    Info << diag_size << endl;
    for (int i = 0; i < diag_size; i++)
    {
        scalarField diag_loc;
        LocalBlock<T> newBlock;
        ((diag_loc.append(fvMat.ref().diag()[i])), ...);
        newBlock.insertDiagElem(diag_loc);
        DiagBlockList.emplace_back(newBlock);
    }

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

    int upper_size = ((fvMat.ref().upper().size()), ...);
    Info << upper_size << endl;
    for (int i = 0; i < upper_size; i++)
    {
        scalarField upper_loc;
        LocalBlock<T> newBlock;
        ((upper_loc.append(fvMat.ref().upper()[i])), ...);
        newBlock.insertDiagElem(upper_loc);
        UpperBlockList.emplace_back(newBlock);
    }
    
    Info << endl;

    printDiagBlockList();
    printLowerBlockList();
    printUpperBlockList();

}

template<class T>
inline void Foam::BlockMatrix<T>::printDiagBlockList()
{
    Info << "Diagonal Blocks" << endl;
    Info << "----------------" << endl;
    for (auto i : DiagBlockList)
    {
        i.printDiag();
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


