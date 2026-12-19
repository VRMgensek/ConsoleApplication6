
#ifdef _WIN32
#define PATH_SEP "\\"
#define PATH_SEP_CHAR '\\'
#include <windows.h>
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#else
#define PATH_SEP "/"
#define PATH_SEP_CHAR '/'
#include <cstdio>
#include <jpeglib.h>
#endif
#include<string>
#include<ctime>
#include<vector>
#include<fstream>
#include <cmath>
#include <iostream>
#define pi 3.14159265358979323846264338327950288419716939937510582097494459230781640628620899862803482534211706798214808651328230664709384460955058223172535940812848111745028410270193852110555964462294895493038196442881097566593344612847564823378678316527120190914564856692346034861045432664821339365870066063155881748815209209628292540917153643678925903600113305305488204665213841469519415116094330572703657595919530921861173819326117931051185480744623799627495673518857527248912279381830119491298336733624406566430860213949463952247371907021798609437027705392171762931767523846748184676694051320005681271452635608277857713427577896091736371787214684409012249534301465495853710507922796892589235
#define _OUTT 0

using namespace std;
struct aa
{
    string s[4];
    double d[3];
    int n;
    vector<int>rx;
};

int main()
{
    ifstream k(".." PATH_SEP "nf.txt");
    unsigned int g = 0;
    int n;
    k >> n;
    vector<aa> a(n);
    for (int i = 0; i < n; i++) {
        k >> a[i].s[0] >> a[i].s[1] >> a[i].s[2] >> a[i].s[3] >> a[i].d[0] >> a[i].d[1] >> a[i].d[2] >> a[i].n;
        a[i].rx.resize(a[i].n);
        for (int h = 0; h < a[i].n; h++) {
            k >> a[i].rx[h];
        }
        g += (unsigned int)(a[i].d[0] * 58832) + (unsigned int)(a[i].d[1] * 93002) + (unsigned int)(a[i].d[2] * 18842);
        
    }
    
    k.close();
    srand(g);
    for (int i = 0; i < n; i++) {
        if (a[i].s[0] == "ob")
        {
            a[i].d[0] = 90 * (rand() % 4);
            a[i].d[1] = (85000 + rand() % 30001) / 100000.0;
            a[i].d[2] = rand() % 2;
        }
    }

    ofstream f(".." PATH_SEP "nf.txt");
    f << n << endl;
    for (int i = 0; i < n; i++) {
        f << a[i].s[0] <<' '<< a[i].s[1] << ' ' << a[i].s[2] << ' ' << a[i].s[3] << ' ' << a[i].d[0] << ' ' << a[i].d[1] << ' ' << a[i].d[2] << ' ' << a[i].n;
        for (int h = 0; h < a[i].n; h++) {
            f << ' ' << a[i].rx[h];
        }
        f << endl;
    }
    f.close();
}
