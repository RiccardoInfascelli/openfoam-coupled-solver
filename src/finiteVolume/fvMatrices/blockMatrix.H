#ifndef BLOCKMATRIX_H
#define BLOCKMATRIX_H


#include "fvMatrix.H"
#include "tmp.H"
#include "UautoPtr.H"

using namespace Foam;

template<class Type>
class blockMatrix
{
private:
    /* data */
    
public:
    blockMatrix();
    blockMatrix( tmp<fvMatrix<Type>> const & U):
    coupled(U){}

    void info();
    void updateMatrix();   

    fvVectorMatrix coupled;
};

#include "blockMatrixI.H"


#endif