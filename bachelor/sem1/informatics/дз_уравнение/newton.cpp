#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double F(double x)
{
    return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}
double dF(double x)
{
    return 3 * cos(sqrt(x)) / (2 * sqrt(x)) + 0.35;
}
double newton(double (*func)(double),double (*deriv)(double), double x, double eps)
{
    double x1;
    do
    {
        x1 = x - func(x) / deriv(x);
        x = x1;
    } while (fabs(func(x)) > eps);
    return x;
}

int main()
{
    double root = newton(F, dF, 2.5, 0.00001);
    cout << fixed << setprecision(10);
    cout << "Root: " << root << endl;
    cout << "F(x): " << F(root) << endl;
    return 0;
}