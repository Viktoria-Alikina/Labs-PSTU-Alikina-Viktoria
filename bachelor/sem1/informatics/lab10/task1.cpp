#include <iostream>
using namespace std;
int main()
{
    int n;
    cout << "Enter the array size: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Incorrect array size";
        return 0;
    }

    int* mas = new int[n];
    cout << "Enter the array elements:" << endl;
    for (int i = 0; i < n; i++)
    {
        cin >> mas[i];
    }

     int k;
    cout << "Enter the element number to be deleted: ";
    cin >> k;

    if (k >= 1 && k <= n)
    {
        int* mas2 = new int[n - 1];
        for (int i = 0, j = 0; i < n; i++)
        {
            if (i != k - 1)
            {
                mas2[j] = mas[i];
                j++;
            }
        }
        delete[] mas;
        mas = mas2;
        n--;
    }
    else
    {
        cout << "Incorrect element number" << endl;
    }

    int p, x;
    cout << "Enter the element number to be added: ";
    cin >> p;
    cout << "Enter a new element: ";
    cin >> x;

    if (p >= 1 && p <= n + 1)
    {
        int* mas3 = new int[n + 1];
        for (int i = 0; i < p - 1; i++)
        {
            mas3[i] = mas[i];
        }
        mas3[p - 1] = x;
        for (int i = p; i < n + 1; i++)
        {
            mas3[i] = mas[i - 1];
        }
        delete[] mas;
        mas = mas3;
        n++;
    }
    else
    {
        cout << "Incorrect element number" << endl;
    }

    cout << "Array: ";
    for (int i = 0; i < n; i++)
    {
        cout << mas[i] << " ";
    }
    cout << endl;
    delete[] mas;

    return 0;
}
