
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
#include <set>
#include <map>
#define pi 3.14159265358979323846264338327950288419716939937510582097494459230781640628620899862803482534211706798214808651328230664709384460955058223172535940812848111745028410270193852110555964462294895493038196442881097566593344612847564823378678316527120190914564856692346034861045432664821339365870066063155881748815209209628292540917153643678925903600113305305488204665213841469519415116094330572703657595919530921861173819326117931051185480744623799627495673518857527248912279381830119491298336733624406566430860213949463952247371907021798609437027705392171762931767523846748184676694051320005681271452635608277857713427577896091736371787214684409012249534301465495853710507922796892589235
#define _OUTT 0

#include "..//metaread.h"
#include <filesystem>
#include <sstream>
#include <algorithm>


void ppp(string& s) {
    int i = s.length() - 1;
    while (i>=0) {
        if (s[i] == '9') {
            s[i] = 'A';
            return;
        }
        else if (s[i] == 'F') {
            s[i] = '0';
            i--;
        }
        else {
            s[i] = s[i]+1;
            return;
        }
    }
}


struct aa
{
    double y;
    double pwo;
};

struct augi
{
    aa a;
    string s ,kt;
};


struct aug
{
    vector<aa> a;
};

struct bmp
{

    vector<string> nm;
    aug au;
    
};


struct grup
{
    int sz;
    vector<bmp> a;
    string s;
    vector<augi> au;
};


struct dataset
{
    double os = 0.8;
    vector<grup> a;
};



int main()
{
    srand(time(0));
    map<string, map<string, vector<string>>> dt;
    vector<augi> test, obuc;
    mtr(dt);
    map <string, pair<int,int>>inp;
    int c = 0;
    //cout << "augmemt chance:   ";
    int ch=0;
    //cin >> ch;
    dataset dd;
    dd.a.resize(dt.size());
    int i = 0;
    for (auto it = dt.begin(); it != dt.end(); it++) {
        cout << it->first << " count:   ";
        dd.a[i].s = it->first;
        cin >> dd.a[i].sz;
        c += dd.a[i].sz;
        dd.a[i].a.resize(it->second.size());
        double hg = it->second.size() / (double)(dd.a[i].sz+10);

        int ii = 0;
        for (auto p = it->second.begin(); p != it->second.end(); p++) {
            for (int k = 0; k < p->second.size(); k++) {
                dd.a[i].a[ii].nm.push_back(p->second[k]);

            }
            ii++;

        }
        ii = 0;
        for (auto p = it->second.begin(); p != it->second.end(); p++) {


            aug gg;
            for (int f = 0; f < 16; f++) {
                aa lk;
                lk.pwo = (328 + 86 * f + rand() % 31);
                for (double f = 0.85; f < 1.15001; ) {
                    lk.y = f;
                    gg.a.push_back(lk);
                    f += (rand() % 25000) / 1000000.0;
                }
                lk.pwo = (328 + 86 * f - 10 - rand() % 21);
                for (double f = 0.85; f < 1.15001; ) {
                    lk.y = f;
                    gg.a.push_back(lk);
                    f += (rand() % 25000) / 1000000.0;
                }

            }
            dd.a[i].a[ii].au = gg;
            ii++;
        }
        ii = 0;


        double tt = 0;
        for (double t2 = 1; t2 < dd.a[i].sz + 10; t2++) {
            int ra = rand() % dd.a[i].a.size();
            while (tt < it->second.size() *t2 /(dd.a[i].sz + 10)) {
                if (dd.a[i].a[ra].au.a.size() == 0)cout << "no objects "<< dd.a[i].a.size();
                augi auu;
                auu.kt = dd.a[i].s;

                int hj = rand() % dd.a[i].a[ra].nm.size();


                auu.s = dd.a[i].a[ra].nm[hj % dd.a[i].a[ra].nm.size()];
                hj = (hj + 1) % dd.a[i].a[ra].nm.size();
   

                int ty = rand() % dd.a[i].a[ra].au.a.size();
                auu.a = dd.a[i].a[ra].au.a[ty];
                
                dd.a[i].a[ra].au.a.erase(dd.a[i].a[ra].au.a.begin() + ty);
                
                dd.a[i].au.push_back(auu);
                tt += hg;

            }
        }



        ii++;
        for (int t = 0; t < dd.a[i].au.size(); t++) {
            augi auu = dd.a[i].au[t];
            int ri = rand() % dd.a[i].au.size();
            dd.a[i].au[t] = dd.a[i].au[ri];
            dd.a[i].au[ri] = auu;
        }
        while (dd.a[i].au.size() > dd.a[i].sz) {
            dd.a[i].au.pop_back();
        }

        for (int t = 0; t < dd.a[i].sz; t++) {
            int ra = rand() % dd.a[i].au.size();
            if (t < dd.a[i].sz * dd.os) {
                obuc.push_back(dd.a[i].au[ra]);
                dd.a[i].au.erase(dd.a[i].au.begin() + ra);
            }
            else {
                test.push_back(dd.a[i].au[ra]);
                dd.a[i].au.erase(dd.a[i].au.begin() + ra);
            }
        }


        i++;
    }


    for (int t = 0; t < test.size(); t++) {
        int ra = rand() % test.size();
        augi gi = test[ra];
        test[ra] = test[t];
        test[t] = test[ra];
    }
    for (int t = 0; t < obuc.size(); t++) {
        int ra = rand() % obuc.size();
        augi gi = obuc[ra];
        obuc[ra] = obuc[t];
        obuc[t] = obuc[ra];
    }


    cout << "size:   ";
    cin >> i;
    int ii2 = i;
    vector<int> g(i);
    while (i > 0) {
        i--;
        cin >> g[i];

    }
    string ot = "";
    for (int ff : g) {
        string j = "";
        while (ff > 0) {
            j += ((ff % 10) + '0');
            ff /= 10;
        }
        reverse(j.begin(), j.end());
        ot += ' ';
        ot += j;
    }


    ofstream f(".." PATH_SEP "nf.txt");
    f << test.size()+obuc.size() << endl;
    string id = "FFFFF";
    for (augi t: test) {
        ppp(id);
        f << "test " << t.kt <<' ' << t.s + ".jpg " << id + ".bmp " << t.a.pwo << ' ' << t.a.y << ' ' << g.size() << ot << endl;
    }
    for (augi t : obuc) {
        ppp(id);
        f << "ob " << t.kt << ' ' << t.s + ".jpg " << id + ".bmp " << t.a.pwo << ' ' << t.a.y << ' ' << g.size() << ot << endl;
    }

    f.close();

   
    
}

