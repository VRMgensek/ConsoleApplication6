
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

int main()
{
    srand(time(0));
    map<string, map<string, vector<string>>> dt;
    mtr(dt);
    map <string, pair<int,int>>inp;
    int c = 0;
    cout << "augmemt chance:   ";
    int ch;
    cin >> ch;
    for (auto it = dt.begin(); it != dt.end() ; it++) {
        cout << it->first << " count:   ";
        cin >> inp[it->first].first;
        c+= inp[it->first].first;
        inp[it->first].second = it->second.size();
    }
    ofstream f(".." PATH_SEP "nf.txt");
    f << c << endl;
    string id = "FFFF";
    for (auto it = inp.begin(); it != inp.end(); it++) {
        int au = 0;
        auto u = dt[it->first].begin();
        for (int i =0; i < it->second.first; i++) {
            
            ppp(id);
            
            if (rand() % 100 <ch && i/ it->second.first==0) {
                f << it->first << ' ' << u->second[rand()%u->second.size()] + ".jpg " << id + ".bmp " << "0 2 384 456\n";
            }
            else {
                f  << it->first << ' ' << u->second[rand() % u->second.size()] + ".jpg " <<id + ".bmp 1 "  << (rand() % 10001) / 10000.0 + 0.5 << ' ' << (rand() % 4) * 90 + (rand() % 10001) / 10000.0*40 + 340 <<" 2 384 456 "<< endl;
            }
            au++;
            au %= 2;
            u++;
            if (u == dt[it->first].end())u = dt[it->first].begin();
        }
    }
    f.close();

   
    
}

