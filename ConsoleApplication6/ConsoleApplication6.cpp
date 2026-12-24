#include "Header.h"



int main()
{
#ifdef _WIN32
    txCreateWindow(1500, 900);
#endif

    int epox;
    cin >> epox;
    epox++;

    string llp = epox % 2 ? "" : "0";

    vector<vector<rgb>> m, m2, m3, m4, m5, sr, pp, pp2, ttt, cpp;

    string folder_in = "dataset" PATH_SEP "raw";
    string folder_out = ".." PATH_SEP "dotaset2" PATH_SEP "train";


    map<string, map<string, vector<string>>> dt;
    ifstream inn(".." PATH_SEP "nf.txt");

    mtr(dt);
    set<string> sl;
    map<string, int> ssl;
    for (auto it = dt.begin(); it != dt.end(); it++) {
        ssl[it->first] = 0;
        ssl[it->first] = ssl.size()-1;
        for (auto iit = it->second.begin(); iit != it->second.end(); iit++) {
            for (int i = 0; i < iit->second.size(); i++) {
                sl.insert(iit->second[i]);
            }
        }
    }
    set<string> ddr;
    int k;
    inn >> k;

    string mtd = "kategory,file_id,class\n";

    zp a;

    map<int, string> pt;
    int gpp = -1;
    if (epox == 1) {
        cout << "ConsoleApplication6.cpp run\n";
    }
    for (int i = 0; i < k; i++) {
        if (epox == 1) {
            if (i * 100 / (k - 1) != gpp) {
                gpp = i * 100 / (k - 1);
                cout << gpp << "%\n";
            }
        }
        int w = 0;
        inn >> a.to >> a.kt >> a.inn >> a.out >> a.a[0] >> a.a[1] >> a.a[2] >> w;
       
        a.b.resize(w);
        for (int o = 0; o < w; o++) {
            inn >> a.b[o];
        }
        if (sl.find(a.inn.substr(0, a.inn.length() - 4)) == sl.end()) {
            throw std::runtime_error("no file");
        }

        bool ww = 0;

        kord ll, lp;
        int t1, t2;
        if (a.to[0] == 'o')
        {
            of_jpg(m, folder_in + PATH_SEP + a.inn, 0);
            square(m);
            p388(m, m2, a.a[0], a.a[1], a.a[2]);
            ll = lv(m2);
            lp = pn(m2);
            t1 = min({ ll.x,ll.y });
            t2 = max({ lp.x,lp.y });
            ww = 1;
            mtd += a.to + "," + llp + a.out + "," + to_string(ssl[a.kt]) + "\n";
        }
        else if (epox == 1){
            of_jpg(m2, folder_in + PATH_SEP + a.inn, 0);
            square(m2);
            ll = lv(m2);
            lp = pn(m2);
            t1 = min({ ll.x,ll.y });
            t2 = max({ lp.x,lp.y });
            ww = 1;

            mtd += a.to + "," + a.out + "," + to_string(ssl[a.kt]) + "\n";
        }
        else {
            mtd += a.to + "," + a.out + "," + to_string(ssl[a.kt]) + "\n";
        }


        for (int d : a.b) {
            if (!i) {
                string ps;
                ps = to_string(d);
                ps = ps + "x" + ps;
                ps = folder_out + PATH_SEP + ps + PATH_SEP;
                pt[d] = ps;
            }
            if (ww)
            {
                pp.clear();
                obr(m2, pp, t1, t1, t2, t2, d, d, 0);

                if (ddr.find(pt[d]) == ddr.end())
                {
                    std::filesystem::create_directories(pt[d]);
                    ddr.insert(pt[d]);
                }
                ofo(pp, pt[d] + llp + a.out);
            }
        }
        
        
    }
    string mtn = to_string(epox) + "metadata.csv";

    for (int d : a.b) {
        pp.clear();
        string ps;
        ps = to_string(d);
        ps = ps + "x" + ps;
        ps = folder_out + PATH_SEP + ps + PATH_SEP;

        ofstream kl(ps + mtn);
        kl << mtd;
        kl.close();
    }






    /*if(a.a[0] != 0)
    {
        li(m, a.a[0]);
    }
    if (a.a[1] != 360)
    {
        dpow(m, m2, a.a[1], 0);
    }
    else {
        m2 = m;
    }
    kord ll = lv(m2), lp = pn(m2);
    int t1 = min({ ll.x,ll.y });
    int t2 = max({ lp.x,lp.y });
    for (int d : a.b) {
        pp.clear();
        obr(m2, pp, t1, t1, t2, t2, d, d, 0);
        string ps;
        int d2 = d;
        d = 0;
        while (d2 > 0) {
            d *= 10;
            d += d2 % 10;
            d2 /= 10;
        }
        while (d > 0) {
            ps += '0' + d % 10;
            d /= 10;
        }
        ps = ps + "x" + ps;
        ps = folder_out + PATH_SEP + ps + PATH_SEP ;

        ofstream kl;
        if (w0) {
            kl.open(ps + "metadata.csv");
            kl << "kategory file_id class\n";
        }
        else {
            kl.open(ps + "metadata.csv",ios::app);
        }
        kl << a.to << ' '<< a.out << ' ' << ssl[a.kt] << endl;;
        kl.close();
        ofo(pp, ps + a.out);
    }*/
    //pri(pp);

    //for (auto it = dt.begin(); it != dt.end(); it++) {
    //    int i50 = 50;
    //    //if (_OUTT) cout << it->first << endl;

    //    vector<string> vv = get_files(folder_out + it->first);

    //    for (string ham : vv) {
    //        if (_OUTT) cout << ham << endl;
    //        //int id = rand() % ham->second.size();
    //        int id = 0;
    //        cout << 50 - i50 << ' ' << folder_out + it->first + PATH_SEP_CHAR + ham + ".bmp" << endl;
    //        of(m, (folder_out + it->first + PATH_SEP_CHAR + ham + ".bmp"), 0);
    //        //ofo(m, folder_out + it->first + '\\' + ham->second[id] + ".bmp");
    //        if (_OUTT) cout << m.size() << ' ' << m[0].size() << endl;
    //        square(m);
    //        //int x = m[0].size(), y = m.size();


    //        vector<int>d = { 0,20,90,108,180,196,270,284 };
    //        vector<float>dd = { 0.5,1,1.5 };


    //        //string nm = "www.y4m";
    //        //prh(224, 224, 10, nm);

    //        for (float q1 : dd) {
    //            m3 = m;
    //            li(m3, q1);

    //            for (int q2 : d) {



    //                m2 = m3;
    //                dpow(m3, m2, q2, 0);

    //                for (int iy = 0; iy < m2.size(); iy++) {
    //                    for (int ix = 0; ix < m2[0].size(); ix++) {
    //                        if (m2[iy][ix].p) {
    //                            m2[iy][ix].m[0] = 0;
    //                            m2[iy][ix].m[1] = 255;
    //                            m2[iy][ix].m[2] = 0;

    //                        }
    //                    }
    //                }




    //                kord ll = lv(m2), lp = pn(m2);;
    //                ///pri(m3);
    //                //if (_OUTT) cout << endl << 'l' << ll.x << ' ' << ll.y << 'p';
    //                //if (_OUTT) cout << lp.x << ' ' << lp.y << endl;

    //                int t1 = min({ ll.x,ll.y });
    //                int t2 = max({ lp.x,lp.y });






    //                obr(m2, pp, t1, t1, t2, t2, 224, 224, 0);

    //                s = char('0' + int(q1)); s += char('0' + int(q1 * 10) % 10); s += '_'; s += char('0' + q2 / 100 % 10); s += char('0' + q2 / 10 % 10); s += char('0' + q2 % 10);
    //                //pri(pp);
    //                //kadd(pp, nm);
    //                //kadd(pp, nm);
    //                //kadd(pp, nm);
    //                //kadd(pp, nm);
    //                //kadd(pp, nm);

    //                //pri(pp);



    //                pri(pp);
    //                ofo(pp, "dataset" PATH_SEP "data2" + PATH_SEP_CHAR + it->first + PATH_SEP_CHAR + ham + "_" + s + ".bmp");

    //            }

    //        }
    //        i50--;



    //    }
    //}



    //dataset\raw50\vasc\ISIC_0031217.jpg
    /*fs::current_path("dataset\\raw50");
    vector<string> gg = get_files(".");
    map<string, vector<string>> dt;
    if (_OUTT) cout << gg.size()<< endl;
    for (int i =0; i < gg.size(); i++) {
        dt[gg[i]] = get_files(gg[i]);
    }
    fs::current_path("..");
    for (int i = 0; i < gg.size(); i++) {
        for (int it = 0; it < dt[gg[i]].size(); it++) {

            of()



        }
    }*/


    //if (_OUTT) cout << 199996 << endl;
    /*for (auto it = dt.begin(); it != dt.end(); it++) {
        if (_OUTT) cout << it->first << endl;
        int i50 = 50;
        for (auto ham = it->second.begin(); ham != it->second.end() && i50 > 0; ham++) {
            if (_OUTT) cout << '\t' << ham->first << endl;
            for (int n = 0; n < ham->second.size(); n++) {
                if (_OUTT) cout << '\t' << '\t' << ham->second[n] << endl;
            }


        }
    }*/



    //if (_OUTT) cout << 888499;
    //of(m, "212.bmp", 0);
    //of_jpg(m2, "ISIC_0024402.jpg", 0);

    ////obr(m2, m4, 0, 0, m2[0].size(), m2.size(), 250, 250, 0);

    ////dpow(m, m2, 30);
    //double i = 1e-300;

    //pri(m2);
    //string name = "www.y4m";
    //prh(600, 600, 8, name);
    //for (double i = 0; i < 360 * 2; i += 5) {
    //    dpow(m2, m3, i, 0);//pri(m3);
    //    obr(m3, pp, 0, 0, m3[0].size(), m3.size(), 600, 600, 0);
    //    li(pp, pow(1.5, sin((360 - i) / 360.0 * 2.0 * pi)));
    //    kadd(pp, name);
    //    ofo(pp, "data2/www.bmp");

    //    if (_OUTT) cout << i / 360 / 1 << endl;
    //}

    //if (_OUTT) if (_OUTT) cout << endl << m4.size() << ' ';
    //if (_OUTT) if (_OUTT) cout << endl << m3.size() << ' ';

}



