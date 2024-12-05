#ifndef BLOCKMATRIXI_H
#define BLOCKMATRIXI_H

#include "blockMatrix.H"
#include <iostream>

using namespace Foam;
    template<class Type>
    void blockMatrix<Type>::info(){
        Info << "Owners: " << coupled.lduAddr().upperAddr() << endl
            << " Neighbours: " << coupled.lduAddr().lowerAddr() << endl
            << " Diag: " << coupled.diag() << endl
            << " Upper: " << coupled.upper() << endl
            << " Lower: " << coupled.lower() << endl
            << "Symmetric: " << coupled.symmetric()<< endl;
            //Info << "source: " << coupled.source() << endl; term for nabla(u)=Source, close to 0 at the start in our case(should be always 0(?))
            //<< "internal coeffs: " << coupled.internalCoeffs() << endl;
        }

    template<class Type>
    void blockMatrix<Type>::updateMatrix(/*Pressure gradient? tmp<VolField<typename outerProduct<vector, Type>::type>> should be the type*/){
        //Rewriting diagonal element
        scalarField newDiag;
        //Info << "Grad(p)" << p << endl;
        for (auto element:coupled.diag())
        {
            newDiag.append(element);
            newDiag.append(1); //Random element, should be replaced with pressure elements, ora whatever you have to add
        }
        //Info << "New Diag: " << newDiag << endl;
        coupled.diag().setSize(newDiag.size());
        coupled.diag().transfer(newDiag); //substitutes coupled.diag() with a new scalarField
        //coupled.setValue(label,type,scalar,scalarField)?
        Info << " Diag: " << coupled.diag() << endl;


        //for updating addressing
        
    }

#endif
