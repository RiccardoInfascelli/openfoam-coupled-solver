#include "LocalBlock.H"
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

template <class T>
inline bool LocalBlock<T>::checkCoupling(int a, int b) const
{
    for (auto i : couplingList)
    {
        if (i.first() == b && i.second() == a)
            return true;
    }
    return false;
}

template <class T>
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
     for (auto i : couplingList)
    {
        Info << i.first() << " " << i.second() << endl;
    }
    Info << endl;
}

template<class T>
inline void LocalBlock<T>::printLower() const
{
    Info << "Lower" << endl;
  for (auto i : lower)
    {
        Info << i << endl;
    }
 for (auto i : localLowerAddr)
    {
        Info << i << " ";
    }
    Info << endl;
}

template<class T>
inline void LocalBlock<T>::printUpper() const
{
    Info << "Upper" << endl;
    for (auto i : upper)
    {
        Info << i << endl;
    }
      for (auto i : localUpperAddr)
    {
        Info << i << " ";
    }
    Info << endl;
    Info << endl;
}

template <class T>
inline void LocalBlock<T>::printCouplingList() const
{
    for (auto i : couplingList)
    {
        Info << i.first() << " " << i.second() << endl;
    }
}

template <class T>
inline void LocalBlock<T>::printLocalLowerAddr() const
{
    for (auto i : localLowerAddr)
    {
        Info << i << " ";
    }
    Info << endl;
}

template <class T>
inline void LocalBlock<T>::printLocalUpperAddr() const
{
    for (auto i : localUpperAddr)
    {
        Info << i << " ";
    }
    Info << endl;
}
