#include "vector.H"
#include "IOstreams.H"
#include "CoupledVector.H"
#include "coupledVector.H"

using namespace Foam;

int main()
{
    vector d(0.5, 0.5, 0.5);

    Info << "*************** Coupled Vector ******************" << endl;
    CoupledVector<vector,double,double,double> x(d, 2.0, 3.0, 4.0);
    CoupledVector<vector,double,double,double> y(d, 2.0, 3.0, 4.0);
    List<double> l{13.0, 14.0, 15.0};

    VectorUP z(d,10.0);
    VectorUPE e(d, 11.0, 12.0);
    VectorGen f(d, l);

    Info << "Vector x: " << x << endl;
    Info <<"First element of x: " << x.get<0>() << endl;
    Info << "x + y: " << x + y << endl;
    Info << "x - y: " << x - y << endl;
    Info << "x * 2: " << x * 2.0 << endl;
    Info << "x / 2: " << x / 2.0 << endl;
    x += y;
    Info << "x += y: " << x << endl;

    Info << "Vector UP: " << z << endl;
    Info << "Vector UPE: " << e << endl;
    Info << l << endl;
    Info << "Vector Gen: " << f << endl;

    Info << "************************************************" << endl;


    return 0;
}
