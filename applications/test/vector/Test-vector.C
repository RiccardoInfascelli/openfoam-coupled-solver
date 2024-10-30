#include "vector.H"
#include "IOstreams.H"
#include "CoupledVector.H"

using namespace Foam;

int main()
{
    Info<< vector::zero << endl
        << vector::one << endl
        << vector::dim << endl
        << vector::rank << endl;

    vector d(0.5, 0.5, 0.5);
    d /= mag(d);
    CoupledVector<double,double,double, double> x(0.11, 0.11, 0.11); 
    CoupledVector<double,double,double,double> y(0.2,0.2,0.2);
    Info << "######### Custom Vector ############" << endl;
    Info << x << endl;
    Info << x.get(0) << endl;
    Info << y << endl;
    Info << x + y << endl;
    Info << x - y << endl;
    if (x == y)
        Info << "x == y" << endl;
    else
        Info << "x != y" << endl;
    Info << x * y << endl;
    Info << CoupledVector<double,double,double,double>::dim << endl;
    Info << CoupledVector<double,double,double,double>::rank << endl;
    //Info << CoupledVector<double,double,double,double>::zero << endl;
    //Info << CoupledVector<double,double,double,double>::one << endl;

    Info << "##################################" << endl;


    vector dSmall = (1e-100)*d;
    dSmall /= mag(dSmall);

    Info<< (dSmall - d) << endl;

    d *= 4.0;

    Info<< d << endl;

    Info<< d + d << endl;

    Info<< magSqr(d) << endl;

    vector d2(0.5, 0.51, -0.5);
    Info<< cmptMax(d2) << " "
        << cmptSum(d2) << " "
        << cmptProduct(d2) << " "
        << cmptMag(d2)
        << endl;
    Info<< min(d, d2) << endl;
    return 0;
}
