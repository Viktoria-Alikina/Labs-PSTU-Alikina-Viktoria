#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;

struct abiturient
{
    char surname[30], name[30], patronymic[30];
    int year, marks[3];
    float average;
};

void create()
{
    FILE *f = fopen("a.dat", "wb");
    abiturient a;
    int n;

    if (f == NULL)
    {
        cout << "file opening error";
        return;
    }

    cout << "the numbers of abiturient: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "enter your surname, name, patronymic: ";
        cin >> a.surname >> a.name >> a.patronymic;
        cout << "year of birth: ";
        cin >> a.year;
        cout << "three marks: ";
        cin >> a.marks[0] >> a.marks[1] >> a.marks[2];
        cout << "average score: ";
        cin >> a.average;

        fwrite(&a, sizeof(a), 1, f);
    }
    fclose(f);
}

void print()
{
    FILE *f = fopen("a.dat", "rb");
    abiturient a;
    int i = 1;

    if (f == NULL)
    {
        cout << "file opening error";
        return;
    }

    while (fread(&a, sizeof(a), 1, f) == 1)
    {
        cout << "\n" << i++ << ". " << a.surname << " " << a.name << " " << a.patronymic << endl;
        cout << "year of birth: " << a.year << endl;
        cout << "marks: " << a.marks[0] << " " << a.marks[1] << " " << a.marks[2] << endl;
        cout << "average score: " << a.average << endl;
    }
    fclose(f);
}

void del()
{
    FILE *f = fopen("a.dat", "rb");
    FILE *t = fopen("temp.dat", "wb");
    abiturient a;
    int n, i = 1;

    if (f == NULL || t == NULL)
    {
        cout << "file opening error";
        if (f) fclose(f);
        if (t) fclose(t);
        return;
    }

    cout << "record number to delete: ";
    cin >> n;

    while (fread(&a, sizeof(a), 1, f) == 1)
    {
        if (i != n)
        {
            fwrite(&a, sizeof(a), 1, t);
        }
        i++;
    }
    fclose(f);
    fclose(t);

    if (n < 1 || n >= i)
    {
        remove("temp.dat");
        cout << "the number was not found";
        return;
    }
    remove("a.dat");
    rename("temp.dat", "a.dat");
    cout << "the record has been deleted";
}

void add()
{
    FILE *f = fopen("a.dat", "rb");
    FILE *t = fopen("temp.dat", "wb");
    abiturient a,b;
    char s[30];
    int found = 0;

    if (f == NULL || t == NULL)
    {
        if (f) fclose(f);
        if (t) fclose(t);
        return;
    }

    cout << "add after each surname ";
    cin >> s;

    cout << "enter surname, name, patronymic of the new abiturient: ";
    cin >> b.surname >> b.name >> b.patronymic;
    cout << "year of birth: ";
    cin >> b.year;
    cout << "three marks: ";
    cin >> b.marks[0] >> b.marks[1] >> b.marks[2];
    cout << "average score: ";
    cin >> b.average;

    while (fread(&a, sizeof(a), 1, f) == 1)
    {
        fwrite(&a, sizeof(a), 1, t);
        if (!found && strcmp(a.surname, s) == 0)
        {
            fwrite(&b, sizeof(b), 1, t);
            found = 1;
        }
    }
    fclose(f);
    fclose(t);

    if (found)
    {
        remove("a.dat");
        rename("temp.dat", "a.dat");
        cout << "the abiturient has been added";
    }
    else
    {
        remove("tempm.dat");
        cout << "surname was not found";
    }
}

int main()
{
    int c;
    do
    {
        cout << "\n\n1 - create the file";
        cout << "\n2 - print the file";
        cout << "\n3 - delete the record";
        cout << "\n4 - add a record";
        cout << "\n0 - exit\n";

        cin >> c;

        switch (c)
        {
            case 1: create(); break;
            case 2: print(); break;
            case 3: del(); break;
            case 4: add(); break;
        }
    }while (c != 0);
    return 0;
}