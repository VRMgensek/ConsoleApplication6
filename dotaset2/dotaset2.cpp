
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
using namespace std;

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
    bool otr;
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
    double os = 0.8,ts=0.2;
    vector<grup> a;
};



int main()
{

    unsigned int seed = 846826662u;
    int k5 = 0;
    cout << "variant (1-5)   ";
    cin >> k5;
    k5--;
    srand(seed);
    map<string, map<string, vector<string>>> dt;
    vector<augi> test, obuc;
    mtr(dt);
    map <string, pair<int, int>>inp;
    int c = 0;
    //cout << "augmemt chance:   ";
    int ch = 0;
    //cin >> ch;
    dataset dd, ddt;
    dd.a.resize(dt.size());
    ddt.a.resize(dt.size()); 

    int i = 0;
    for (auto it = dt.begin(); it != dt.end(); it++) {
        cout << it->first << " count:   ";
        dd.a[i].s = it->first;
        ddt.a[i].s = it->first;
        std::cin >> dd.a[i].sz;
        c += dd.a[i].sz;

        int ll = it->second.size() * dd.ts + (bool)(0.01<abs(it->second.size() * dd.ts -(int)(it->second.size() * dd.ts)));
        if (dd.a[i].sz * dd.ts > ll) {
            dd.a[i].sz = dd.a[i].sz - ll;
            ddt.a[i].sz = ll;

        }
        else { 
            ddt.a[i].sz = dd.a[i].sz * dd.ts;
            dd.a[i].sz *= dd.os;
        }


        dd.a[i].a.resize(it->second.size());
        int ds1 = 0, ds2 = 0;

        for (auto p = it->second.begin(); p != it->second.end(); p++) {
            dd.a[i].a[ds2].nm = p->second;
            ds2++;
        }


        vector<int> re(dd.a[i].a.size()),r2;
        for (int e = 0; e < dd.a[i].a.size(); e++) {
            re[e] = e;
        }
        for (int e = 0; e < dd.a[i].a.size(); e++) {
            int ra = rand()% dd.a[i].a.size();
            int rr = re[ra];
            re[ra] = re[e];
            re[e] = rr;
        }
        for (int e = 0,ee = ddt.a[i].sz * k5; e < ddt.a[i].sz; e++,ee++) {
            ee %= dd.a[i].a.size();
            r2.push_back(re[ee]);
        }
        for (int e = 0; e+1 < r2.size(); e++) {
            for (int ee = e+1; ee < r2.size(); ee++) {
                if (r2[e] < r2[ee])r2[ee]--;
            }
        }

        for (int h = 0; h < r2.size(); h++) {
            ddt.a[i].a.push_back(dd.a[i].a[r2[h]]);
            dd.a[i].a.erase(dd.a[i].a.begin() + r2[h]);
        }

        while (dd.a[i].a.size() > dd.a[i].sz) {
            int ra = rand() % dd.a[i].a.size();
            dd.a[i].a.erase(dd.a[i].a.begin() + ra);
        }
        i++; 
    }
    srand(seed);
    {
        aug gg;
        for (int f = 0; f < 360; f += 90) {
            aa lk;
            lk.pwo = (f);
            for (double ff = 0.95; ff >= 0.85; ff -= 0.025) {
                lk.y = ff;
                lk.otr = 0;
                gg.a.push_back(lk);
                lk.otr = 1;
                gg.a.push_back(lk);
            }
            lk.pwo = (f);
            for (double ff = 1.025; ff <= 1.15; ff += 0.025) {
                lk.y = ff;
                lk.otr = 0;
                gg.a.push_back(lk);
                lk.otr = 1;
                gg.a.push_back(lk);
            }
        }
        for (int m = 0; m < dd.a.size(); m++) {
            for (int m2 = 0; m2 < dd.a[m].a.size(); m2++) {
                dd.a[m].a[m2].au = gg;
            }
        }
    }

    for (int i = 0; i < dd.a.size(); i++) {
        vector<augi> a2;

        for (int ii = 0; ii < dd.a[i].a.size() && a2.size() < dd.a[i].sz; ii++) {
            augi auu;
            auu.kt = dd.a[i].s;
            auu.s = dd.a[i].a[ii].nm[rand() % dd.a[i].a[ii].nm.size()];
            auu.a.otr = 0;
            auu.a.pwo = 0;
            auu.a.y = 1;
            a2.push_back(auu);
        }

        bool has_augs = true;
        while (a2.size() < dd.a[i].sz && has_augs) {
            has_augs = false;
            for (int ii = 0; ii < dd.a[i].a.size() && a2.size() < dd.a[i].sz; ii++) {
                if (dd.a[i].a[ii].au.a.empty()) continue; 

                has_augs = true;
                int ra = rand() % dd.a[i].a[ii].au.a.size();
                augi auu;
                auu.kt = dd.a[i].s;
                auu.s = dd.a[i].a[ii].nm[rand() % dd.a[i].a[ii].nm.size()];

                auu.a = dd.a[i].a[ii].au.a[ra];
                a2.push_back(auu);
                dd.a[i].a[ii].au.a.erase(dd.a[i].a[ii].au.a.begin() + ra);
            }
        }

        if (a2.size() != dd.a[i].sz) {
            cout << "no objects for " << dd.a[i].s << ": got " << a2.size() << " of " << dd.a[i].sz << endl;
        }
        while (a2.size() > 0) {
            obuc.push_back(a2.back());
            a2.pop_back();
        }
    }

    for (int i = 0; i < ddt.a.size(); i++) {
        for (int ii = 0; ii < ddt.a[i].a.size(); ii++) {
            augi auu;
            auu.kt = ddt.a[i].s;
            auu.s = ddt.a[i].a[ii].nm[rand() % ddt.a[i].a[ii].nm.size()];
            auu.a.otr = 0;
            auu.a.pwo = 0;
            auu.a.y = 1;
            test.push_back(auu);
        }
    }
    for (int i = 0; i < obuc.size(); i++) {
        augi auu = obuc[i];
        int ra = rand()% obuc.size();
        obuc[i]= obuc[ra];
        obuc[ra] = auu;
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
        f << "test " << t.kt <<' ' << t.s + ".jpg " << id + ".bmp " << t.a.pwo << ' ' << t.a.y << ' ' << t.a.otr << ' ' << g.size() << ot << endl;
    }
    for (augi t : obuc) {
        ppp(id);
        f << "ob " << t.kt << ' ' << t.s + ".jpg " << id + ".bmp " << t.a.pwo << ' ' << t.a.y << ' ' << t.a.otr << ' ' << g.size() << ot << endl;
    }

    f.close();
//
//const int gg = 2235;
//ifstream kk(".." PATH_SEP "nf.txt");
//string l[gg];
//string hh;
//for (int i = 0; i < gg; i++) {
//    kk >> hh >> l[i] >> hh;
//}
//ofstream jj("1.txt");
//for (auto it = dt.begin(); it != dt.end(); it++) {
//    jj << it->first << ' ' << it->second.size() << endl;
//    int m = 0;
//    for (auto i = it->second.begin(); i != it->second.end(); i++) {
//        jj << i->first << ' ';
//        int j = 0;
//        for (int ii = 0; ii < i->second.size(); ii++) {
//            //jj << i->second[ii] << ' ';
//
//            for (int t = 0; t < gg; t++) {
//
//                if (l[t] == i->second[ii] + ".jpg")j++;
//            }
//        }
//        jj << j << endl;
//        m += j;
//    }
//    cout << m << endl;
//}
//jj.close();
//kk.close();
    
}

