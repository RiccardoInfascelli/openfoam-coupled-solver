
// template<class T>
// template<class... Args>
// BlockMatrix<T>::BlockMatrix(const Args&...  fvMat)
// {
//     // int diag_size = {fvMat.diag().size() ...};
//     // Info << diag_size << endl;
//     // for (int i = 0; i < diag_size; i++)
//     // {
//     //     scalarField diag_loc;
//     //     {diag_loc.append(fvMat.diag()[i] ...);};
//     // }
// }



template <class T>
template <class... Args>
inline Foam::BlockMatrix<T>::BlockMatrix(const Args &...fvMat)
{
    Info << "Mannaggia a ddio";
}
