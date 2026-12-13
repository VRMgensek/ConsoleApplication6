
#pragma once
#include <fstream>
#include <map>
#include <string>
#include <sstream>
#include <vector>
#ifdef _WIN32
#define PATH_SEP "\\"
#define PATH_SEP_CHAR '\\'
#else
#define PATH_SEP "/"
#define PATH_SEP_CHAR '/'
#endif




using namespace std;

void mtr(map<string, map<string, vector<string>>> & dt)//kategory : HAM : ISIC
{
    dt.clear();
    ifstream inn(".." PATH_SEP "ConsoleApplication6" PATH_SEP "dataset" PATH_SEP "HAM10000_metadata.csv");
    string s;
    stringstream aaa;
    getline(inn, s);
    for (int ii = 0; ii <= 10016; ii++) {
        getline(inn, s);
        aaa.clear();
        aaa.str(s);
        string s1[3];
        for (int i = 0; i < 3; i++) {
            getline(aaa, s1[i], ',');

        }
        dt[s1[2]][s1[0]].push_back(s1[1]);
    }
    inn.close();
}
