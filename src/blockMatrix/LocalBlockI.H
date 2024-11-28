template<class T>
inline LocalBlock<T>::LocalBlock() 
: 
    diag(T::size), lower(T::size), upper(T::size)
{
}


template<class T>
inline void LocalBlock<T>::insertDiagElem(const scalarField & diag)
{
    this->diag = diag;
}

template<class T>
inline void LocalBlock<T>::insertLowerElem(const scalarField & lower)
{
    this->lower = lower;
}

template<class T>
inline void LocalBlock<T>::insertUpperElem(const scalarField & upper)
{
    this->upper = upper;
}

template<class T>
inline void LocalBlock<T>::printDiag() const
{
    int count = 0;
    for (auto i : diag)
    {
        for (int i = 0; i < count; i++)
            Info << " ";
        Info << i << endl;
        count += 6;
    }
}

template<class T>
inline void LocalBlock<T>::printLower() const
{
  for (auto i : lower)
    {
        Info << i << endl;
    }
}

template<class T>
inline void LocalBlock<T>::printUpper() const
{
    for (auto i : upper)
    {
        Info << i << " " << endl;
    }
}