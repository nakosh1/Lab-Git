#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <cmath>
#include <cctype>
#include <cstdio>
using namespace std;


void checkValidInput(istream& in)
{
    if (in.fail())
    {
        throw "Incorrect input";
    }
    int next = in.peek();
    if (next != EOF && !isspace(next))
    {
        throw "Incorrect input";
    }
}

void checkValidParams(int n)
{
    if (n < 2)
    {
        throw "n must be >= 2";
    }
}

void checkValidInterval(double a, double b, double h)
{
    if (h <= 0)
    {
        throw "h must be > 0";
    }
    if (a > b)
    {
        throw "a must be <= b";
    }
}

double calculate(int n, double x)
{
    double y = 0;
    if (x < 0)
    {
        for (int i = 1; i <= n - 1; i++)
            for (int j = 1; j <= n; j++)
                y += x - i + j;
    }
    else
    {
        for (int i = 1; i <= n - 1; i++)
            y += x / i;
    }
    return y;
}

int countPoints(double a, double b, double h)
{
    return (int)floor((b - a) / h + 1e-9) + 1;
}

double getX(double a, double h, int k)
{
    double x = a + k * h;
    if (fabs(x) < h * 1e-9)
    {
        x = 0;
    }
    return x;
}

struct Params
{
    int n;
    double a, b, h;
};

struct Point
{
    double x, y;
};

Params readFromKeyboard()
{
    Params p;
    cout << "Input n>=2, n=";
    cin >> p.n;
    checkValidInput(cin);
    checkValidParams(p.n);
    cout << "Input a=";
    cin >> p.a;
    checkValidInput(cin);
    cout << "Input b=";
    cin >> p.b;
    checkValidInput(cin);
    cout << "Input h=";
    cin >> p.h;
    checkValidInput(cin);
    checkValidInterval(p.a, p.b, p.h);
    return p;
}

Params readFromFile(const string& fileName)
{
    ifstream fin(fileName);
    if (!fin.is_open())
    {
        throw "Cannot open file";
    }
    Params p;
    fin >> p.n;
    checkValidInput(fin);
    fin >> p.a;
    checkValidInput(fin);
    fin >> p.b;
    checkValidInput(fin);
    fin >> p.h;
    checkValidInput(fin);
    checkValidParams(p.n);
    checkValidInterval(p.a, p.b, p.h);
    return p;
}

vector<Point> buildTable(const Params& p)
{
    vector<Point> table;
    int count = countPoints(p.a, p.b, p.h);
    for (int k = 0; k < count; k++)
    {
        Point pt;
        pt.x = getX(p.a, p.h, k);
        pt.y = calculate(p.n, pt.x);
        table.push_back(pt);
    }
    return table;
}

string pointToString(const Point& pt)
{
    ostringstream out;
    out << "x= " << pt.x << ";  y= " << pt.y;
    return out.str();
}

Point findMin(const vector<Point>& table)
{
    Point result = table[0];
    for (size_t i = 1; i < table.size(); i++)
        if (table[i].y < result.y)
            result = table[i];
    return result;
}

Point findMax(const vector<Point>& table)
{
    Point result = table[0];
    for (size_t i = 1; i < table.size(); i++)
        if (table[i].y > result.y)
            result = table[i];
    return result;
}

void printReport(ostream& out, const Params& p, const vector<Point>& table)
{
    out << "n= " << p.n << ";  a= " << p.a << ";  b= " << p.b
        << ";  h= " << p.h << endl;
    for (size_t i = 0; i < table.size(); i++)
        out << pointToString(table[i]) << endl;
    out << "Min: " << pointToString(findMin(table)) << endl;
    out << "Max: " << pointToString(findMax(table)) << endl;
}

void processParams(const Params& p)
{
    vector<Point> table = buildTable(p);
    printReport(cout, p, table);

    string answer, fileName;
    cout << "Save results to file? (y/n): ";
    cin >> answer;
    if (answer == "y" || answer == "Y")
    {
        cout << "File name: ";
        cin >> fileName;
        ofstream fout(fileName);
        if (!fout.is_open())
        {
            throw "Cannot create file";
        }
        printReport(fout, p, table);
        cout << "Results saved to " << fileName << endl;
    }
}

int main()
{
    while (true)
    {
        cout << endl << "1 - input from keyboard" << endl
             << "2 - input from file" << endl
             << "0 - exit program" << endl << "Choice: ";
        string choice, fileName;
        if (!(cin >> choice) || choice == "0")
        {
            break;
        }

        try
        {
            if (choice == "1")
            {
                processParams(readFromKeyboard());
            }
            else if (choice == "2")
            {
                cout << "File name: ";
                cin >> fileName;
                processParams(readFromFile(fileName));
            }
            else
            {
                throw "Unknown menu item";
            }
        }
        catch (const char* ex)
        {
            cout << "Error: " << ex << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return 0;
}
