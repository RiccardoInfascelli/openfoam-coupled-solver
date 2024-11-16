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

    VectorUpe e(d, 11.0, 12.0);
    auto e_flat = e.flatten();

    //VectorUpeX f(d,1.0 ,2.0 , l);
    //auto f_flat = f.flatten();

    Info << "Vector x: " << x << endl;
    Info <<"First element of x: " << x.get<0>() << endl;
    Info << "x + y: " << x + y << endl;
    Info << "x - y: " << x - y << endl;
    Info << "x * 2: " << x * 2.0 << endl;
    Info << "x / 2: " << x / 2.0 << endl;
    x += y;
    Info << "x += y: " << x << endl << endl;

    Info << "Vector UP: " << z << endl;
    Info << "Vector UP comps: " << z.x()  << ", " << z.y() << ", " << z.z() << ", " << z.p() << endl;
    Info << "Vector UP flat: " << z_flat << endl << endl;

    Info << "Vector UPE: " << e << endl;
    Info << "Vector UPE comps: " << e.x()  << ", " << e.y() << ", " << e.z() << ", " << e.p() << ", " << e.e() << endl;
    Info << "Vector UPE flat: " << e_flat << endl << endl;

    //Info << "Vector UPEX: " << f << endl;
    //Info << "List of scalars: " << l << endl;
    //Info << "Vector UPEX comps: " << f.x()  << ", " << f.y() << ", " << f.z() << ", " << f.p() << ", " << f.e() << ", " << f.c() <<endl;
    //Info << "Vector UPEX flat: " << f_flat << endl << endl;

    Info << "******************************************************" << endl;

    return 0;
}
