#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x)
{
    return 3 * sin(sqrt(x)) + 0.35 * x - 3.8;
}
double iteration(double (*func)(double), double a, double b, double eps)
{
    double x0 = (a + b) / 2.0;
    double x1;
    double g = 0.8;
    int n = 0;

    do
    {
        x1 = x0 - func(x0);
        n++;
        cout << n << fixed << setprecision(10) << x1 << endl;
        if (x1 < a || x1 > b)
        {
            cout << "Error" << endl;
            return x1;
        }
        x0 = x1;
    } while (fabs(x1 - (x1 + func(x1))) > eps * (1 - q)/q);
    cout << "the number of iteration" << n << endl;
    return x1;
}
int main()
{
    double a = 3.0;
    double b = 2.0;
    double eps = 0.00001;
    double root = iteration(F, a, b, eps);

    cout << fixed << setprecision(10);
    cout << "\nthe root of the equation" << root << endl;
    cout << "check f(x): " << f(root) << endl;
    return 0;
}