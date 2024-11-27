
#include "argList.H"
#include "pisoControl.H"
#include "pressureReference.H"
#include "findRefCell.H"
#include "constrainPressure.H"
#include "constrainHbyA.H"
#include "adjustPhi.H"

#include "fvcDdt.H"
#include "fvcGrad.H"
#include "fvcFlux.H"

#include "fvmDdt.H"
#include "fvmDiv.H"
#include "fvmLaplacian.H"
#include "BlockMatrix.H"

int main(int argc, char *argv[]){
    #include "createTime.H"
    #include "createMesh.H"

    #include "createFields.H"

    BlockMatrix(fvm::ddt(U));
    return 0;
}