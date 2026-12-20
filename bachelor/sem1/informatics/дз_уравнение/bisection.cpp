#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double F(double x)
{
    return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}

double bisection(double (*func)(double), double a, double b, double eps)
{
    double c;
    while ((b - a) / 2 > eps)
    {
        c = (a + b) / 2;
        if (func(a) * func(c) < 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
    }
    return (a + b) / 2;
}

int main()
{
    double root = bisection(F, 2, 3, 0.00001);

    cout << fixed << setprecision(10);
    cout << "Root: " << root << endl;
    cout << "F(x): " << F(root) << endl;
    return 0;
}