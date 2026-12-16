#include <iostream>
#include <fstream>

using namespace std;

bool CanBeSqrtValue(double x)
{
    return x >= 0.0;
}

void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary);
    char ch;
    double x;
    do
    {
        cout << "Enter real number: ";
        cin >> x;
        fout.write((char*)&x, sizeof(x));

        cout << "Continue? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);
    cout << "File \"" << fname << "\" content:" << endl;
    double x;
    while (fin.read((char*)&x, sizeof(x)))
    {
        cout << x << endl;
    }
    cout << endl;
}

void ProcessBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);
    ofstream g(gname, ios::binary);
    double x;
    while (f.read((char*)&x, sizeof(x)))
    {
        if (!CanBeSqrtValue(x))
        {
            g.write((char*)&x, sizeof(x));
        }
    }
}

int main()
{
    char fname[100];
    cout << "Enter file name 1: ";
    cin >> fname;

    CreateBIN(fname);
    PrintBIN(fname);

    char gname[100];
    cout << "Enter file name 2: ";
    cin >> gname;

    ProcessBIN(fname, gname);
    PrintBIN(gname);

    return 0;
}