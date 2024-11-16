#include "vector.H"
#include "VectorN.H"
#include "IOstreams.H"
#include "CoupledVector.H"
#include "coupledVector.H"

#include "vectorUp.H"
//#include "vectorUpe.H"
//#include "vectorUpeX.H"

using namespace Foam;

int main()
{
    vector d(0.1, 0.2, 0.3);

    Info << "*************** Coupled Vector Test ******************" << endl;
    CoupledVector<vector,double,double,double> x(d, 2.0, 3.0, 4.0);
    CoupledVector<vector,double,double,double> y(d, 2.0, 3.0, 4.0);
    scalarList l{13.0, 14.0, 15.0};

    VectorUp z(d,10.0);
    auto z_flat = z.flatten();
    //VectorUpe e(d, 11.0, 12.0);
    //VectorUpeX f(d,1.0 ,2.0 , l);

    Info << "Vector x: " << x << endl;
    Info <<"First element of x: " << x.get<0>() << endl;
    Info << "x + y: " << x + y << endl;
    Info << "x - y: " << x - y << endl;
    Info << "x * 2: " << x * 2.0 << endl;
    Info << "x / 2: " << x / 2.0 << endl;
    x += y;
    Info << "x += y: " << x << endl << endl;

    Info << "Vector UP: " << z << endl << endl;
    //Info << "Vecotr UP elements: " << z[0] << ", " << z[1] << endl << endl;
    Info << "Vector UP comps: " << z.x()  << ", " << z.y() << ", " << z.z() << endl;
    Info << "Vector UP flat: " << z_flat << endl << endl;

    // Info << "Vector UPE: " << e << endl;

    // Info << "Accessing the Energy term (at index 2 not 5): " << e.get<0>().y() << endl << endl;

    Info << "List of scalars: " << l << endl;

    // Info << "Vector Gen: " << f << endl;

    Info << "******************************************************" << endl;

    return 0;
}
