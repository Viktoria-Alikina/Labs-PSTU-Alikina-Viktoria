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

    return 0;
}
