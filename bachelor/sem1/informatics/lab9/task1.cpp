#include <iostream>
#include <cstdio>
using namespace std;
int main()
{
    const int max = 255;
    FILE *in, *out;
    char buf[max];
    in = fopen("F1.txt", "r");
    out = fopen("F2.txt", "w");
    if (in == NULL || out == NULL)
    {
        cout << "Error opening file" << endl;
        if (in != NULL)
        {
            fclose(in);
        }
        if (out != NULL)
        {
            fclose(out);
        }
        return 1;
    }
    int num = 1;
    while (fgets(buf, max, in) != NULL)
    {
        if (num % 2 == 0)
        {
            fputs(buf, out);
        }
        num ++;
    }
    fclose(in);
    fclose(out);

    in = fopen("F1.txt", "rb");
    fseek(in, 0, SEEK_END);
    long size1 = ftell(in);
    fclose(in);

    out = fopen("F2.txt", "rb");
    fseek(out, 0, SEEK_END);
    long size2 = ftell(out);
    fclose(out);

    cout << "F1 file size: " << size1 << " bytes" << endl;
    cout << "F2 file size: " << size2 << " bytes" << endl;
    return 0;
}
