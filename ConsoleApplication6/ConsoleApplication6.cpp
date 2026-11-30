#ifdef _WIN32
#define PATH_SEP "\\"
#define PATH_SEP_CHAR '\\'
#include "TXLib.h"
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
#include<vector>
#include<fstream>
#include <cmath>
#include <iostream>
#include <set>
#include <map>
#define pi 3.14159265358979323846264338327950288419716939937510582097494459230781640628620899862803482534211706798214808651328230664709384460955058223172535940812848111745028410270193852110555964462294895493038196442881097566593344612847564823378678316527120190914564856692346034861045432664821339365870066063155881748815209209628292540917153643678925903600113305305488204665213841469519415116094330572703657595919530921861173819326117931051185480744623799627495673518857527248912279381830119491298336733624406566430860213949463952247371907021798609437027705392171762931767523846748184676694051320005681271452635608277857713427577896091736371787214684409012249534301465495853710507922796892589235
#define _OUTT 0


#include <filesystem>
#include <sstream>






//#include <opencv.hpp>
using namespace std;
namespace fs = std::filesystem;
int Gx = 0, Gy = 0;
struct kord
{
    double x, y;
};
kord mi(kord q1, kord q2, kord q3, kord q4) {
    if (q1.x > q2.x)q1.x = q2.x;
    if (q3.x > q4.x)q3.x = q4.x;
    if (q1.x > q3.x)q1.x = q3.x;
    if (q1.y > q2.y)q1.y = q2.y;
    if (q3.y > q4.y)q3.y = q4.y;
    if (q1.y > q3.y)q1.y = q3.y;
    return q1;
}
kord ma(kord q1, kord q2, kord q3, kord q4) {
    if (q1.x < q2.x)q1.x = q2.x;
    if (q3.x < q4.x)q3.x = q4.x;
    if (q1.x < q3.x)q1.x = q3.x;
    if (q1.y < q2.y)q1.y = q2.y;
    if (q3.y < q4.y)q3.y = q4.y;
    if (q1.y < q3.y)q1.y = q3.y;
    return q1;
}
kord& operator += (kord& a, kord& b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}
kord& operator-= (kord& a, kord& b) {
    a.x -= b.x;
    a.y -= b.y;
    return a;
}
struct rgb
{
    unsigned char m[3] = { 255,255,255 };
    bool p = 0;
};



rgb fon = { 255,0,0 };
long double ln(int x1, int y1, int x2, int y2) {
    return sqrtl((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

void prh(int y, int x, int fps, string fn) {
    ofstream f;
    f.open(fn);
    f << "YUV4MPEG2 W" << x << " H" << y << " F" << fps << ":1 Ip A1:1 C444\n";
    f.close();
    Gx = x;
    Gy = y;
}
void kadd(vector<vector<rgb>>& bm, string fn) {
    ofstream f;
    bool w = 0;
    if (bm.size() == Gy) {
        w = 1;
        for (int i = 0; i < Gy; i++) {
            if (bm[i].size() != Gx) {
                w = 0;
                break;
            }
        }
    }
    if (w) {


        f.open(fn, ios::binary | ios::app);

        f << "FRAME\n";
        for (int iy = 0; iy < Gy; iy++) {
            for (int ix = 0; ix < Gx; ix++) {
                f << unsigned char(0.299 * bm[iy][ix].m[0] + 0.587 * bm[iy][ix].m[1] + 0.114 * bm[iy][ix].m[2]);
            }
        }
        for (int iy = 0; iy < Gy; iy++) {
            for (int ix = 0; ix < Gx; ix++) {
                f << unsigned char(-0.1687 * bm[iy][ix].m[0] - 0.3313 * bm[iy][ix].m[1] + 0.5 * bm[iy][ix].m[2] + 128);
            }
        }
        for (int iy = 0; iy < Gy; iy++) {
            for (int ix = 0; ix < Gx; ix++) {
                f << unsigned char(0.5 * bm[iy][ix].m[0] - 0.4187 * bm[iy][ix].m[1] - 0.0813 * bm[iy][ix].m[2] + 128);
            }
        }


        f.close();
    }
    else {
        if (_OUTT) if (_OUTT) cout << "errrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr";
    }










}
void pri(std::vector<std::vector<rgb>>& bm) {
#ifdef _WIN32
    // Локально на Windows рисуем в окне TXLib
    for (int y = 0; y < bm.size(); y++) {
        for (int x = 0; x < bm[y].size(); x++) {
            txSetPixel(10 + x, 10 + y, RGB(bm[y][x].m[0], bm[y][x].m[1], bm[y][x].m[2]));
        }
    }
#else
    // В Google Colab (Linux) сохраняем матрицу пикселей в файл output.ppm
    if (bm.empty() || bm[0].empty()) return;
    int height = bm.size();
    int width = bm[0].size();

    std::ofstream out("output.ppm", std::ios::binary);
    out << "P6\n" << width << " " << height << "\n255\n";
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned char r = static_cast<unsigned char>(bm[y][x].m[0]);
            unsigned char g = static_cast<unsigned char>(bm[y][x].m[1]);
            unsigned char b = static_cast<unsigned char>(bm[y][x].m[2]);
            out.write(reinterpret_cast<char*>(&r), 1);
            out.write(reinterpret_cast<char*>(&g), 1);
            out.write(reinterpret_cast<char*>(&b), 1);
        }
    }
    out.close();
#endif
}
void priproz(vector<vector<rgb>>& bm) {
    for (int y = 0; y < bm.size(); y++) {
        for (int x = 0; x < bm[y].size(); x++) {
            if (bm[y][x].p) {
                txSetPixel(10 + x, 10 + y, RGB(0, 0, 0));
            }
            else {
                txSetPixel(10 + x, 10 + y, RGB(bm[y][x].m[0], bm[y][x].m[1], bm[y][x].m[2]));
            }
        }
    }
}
void of_jpg(vector<vector<rgb>>& bm, string fn, bool pr) {
#ifdef _WIN32
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    wstring wfn(fn.begin(), fn.end());
    Gdiplus::Bitmap* bmp = new Gdiplus::Bitmap(wfn.c_str());

    if (bmp->GetLastStatus() == Gdiplus::Ok) {
        int gx = bmp->GetWidth();
        int gy = bmp->GetHeight();

        bm.clear();
        bm.resize(gy);
        for (int y = 0; y < gy; y++) {
            bm[y].resize(gx);
            for (int x = 0; x < gx; x++) {
                Gdiplus::Color color;
                bmp->GetPixel(x, y, &color);

                bm[y][x].m[0] = color.GetR();
                bm[y][x].m[1] = color.GetG();
                bm[y][x].m[2] = color.GetB();
                bm[y][x].p = 0;

                if (pr) {
                    if (abs(bm[y][x].m[0] - fon.m[0]) + abs(bm[y][x].m[1] - fon.m[1]) + abs(bm[y][x].m[2] - fon.m[2]) < 50) {
                        bm[y][x].p = 1;
                    }
                }
            }
        }
    }

    delete bmp;
    Gdiplus::GdiplusShutdown(gdiplusToken);
#else
    FILE* infile = fopen(fn.c_str(), "rb");
    if (!infile) return;

    struct jpeg_decompress_struct cinfo;
    struct jpeg_error_mgr jerr;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, infile);
    jpeg_read_header(&cinfo, TRUE);
    cinfo.out_color_space = JCS_RGB; // Принудительно читаем в формате RGB
    jpeg_start_decompress(&cinfo);

    int gx = cinfo.output_width;
    int gy = cinfo.output_height;
    int row_stride = gx * 3;

    bm.clear();
    bm.resize(gy);

    vector<unsigned char> row_buffer(row_stride);
    unsigned char* row_ptr = row_buffer.data();

    for (int y = 0; y < gy; y++) {
        jpeg_read_scanlines(&cinfo, &row_ptr, 1);
        bm[y].resize(gx);
        for (int x = 0; x < gx; x++) {
            bm[y][x].m[0] = row_buffer[x * 3 + 0]; // R
            bm[y][x].m[1] = row_buffer[x * 3 + 1]; // G
            bm[y][x].m[2] = row_buffer[x * 3 + 2]; // B
            bm[y][x].p = 0;

            if (pr) {
                if (abs(bm[y][x].m[0] - fon.m[0]) + abs(bm[y][x].m[1] - fon.m[1]) + abs(bm[y][x].m[2] - fon.m[2]) < 50) {
                    bm[y][x].p = 1;
                }
            }
        }
    }

    jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);
#endif
}

void of(vector<vector<rgb>>& bm, string fn, bool pr) {
    ifstream ff;
    ff.open(fn, std::ios::binary);

    rgb q0;
    unsigned __int16 type = 0, m, k = 0;
    unsigned __int32 size = 0, sdvg = 0, gx = 0, gy = 0;
    char s[120];
    ff.read(s, 54);


    for (int i = 0; i < 2; i++) {
        type <<= 8;
        type |= unsigned char(s[i]);
    }
    for (int i = 2, r = 0; i < 6; i++, r += 8) {
        size |= unsigned char(s[i]) << r;
    }
    for (int i = 0x12, r = 0; i < 0x16; i++, r += 8) {
        gx |= unsigned char(s[i]) << r;
    }
    for (int i = 0x16, r = 0; i < 0x16 + 4; i++, r += 8) {
        gy |= unsigned char(s[i]) << r;
    }
    for (int i = 0xa, r = 0; i < 0xa + 4; i++, r += 8) {
        sdvg |= unsigned char(s[i]) << r;
    }
    for (int i = 0xa, r = 0; i < 0xa + 2; i++, r += 8) {
        k |= unsigned char(s[i]) << r;
    }

    //if (_OUTT) if (_OUTT) cout << gx << ' ' << gy << " " << k<< endl;
    ff.close();
    ifstream f;
    f.open(fn, std::ios::binary);
    f.read(s, k);
    int yy = 0;
    bm.resize(gy);
    for (int y = 0; y < gy; y++) {
        bm[gy - y - 1].resize(gx);
        for (int x = 0; x < gx; x++) {
            char cl[3];
            f.read(cl, 3);

            //txSetPixel(10+x, 10+gy - y - 1, RGB(unsigned char(cl[2]), unsigned char(cl[1]), unsigned char(cl[0])));
            bm[gy - y - 1][x].m[0] = unsigned char(cl[2]);
            bm[gy - y - 1][x].m[1] = unsigned char(cl[1]);
            bm[gy - y - 1][x].m[2] = unsigned char(cl[0]);
            if (pr)
            {
                if (abs(bm[gy - y - 1][x].m[0] - fon.m[0]) + abs(bm[gy - y - 1][x].m[1] - fon.m[1]) + abs(bm[gy - y - 1][x].m[2] - fon.m[2]) < 50)
                {
                    bm[gy - y - 1][x].p = 1;
                }
            }
        }
        f.read(s, gx % 4);
    }


    f.close();


}
void square(vector<vector<rgb>>& bm) {


    int l = bm.size() > bm[0].size() ? bm.size() : bm[0].size();
    int m = bm.size() + bm[0].size() - l;
    int ot = (l - m) / 2;
    rgb fof = { 0,0,255,1 };
    vector<vector<rgb>> a(l, vector<rgb>(l, fof));
    if (bm.size() < l) {
        for (int y = 0; y < bm.size(); y++) {
            for (int x = 0; x < bm[0].size(); x++) {
                a[ot + y][x] = bm[y][x];
                a[ot + y][x].p = 0;
            }
        }
    }
    else {
        for (int y = 0; y < bm.size(); y++) {
            for (int x = 0; x < bm[0].size(); x++) {
                a[y][ot + x] = bm[y][x];
                a[y][ot + x].p = 0;
            }
        }
    }
    bm = a;

}

void obr(vector<vector<rgb>>& inn, vector<vector<rgb>>& out, int x1, int y1, int x2, int y2, int lx, int ly, double rasm = 0) {

    out.resize(ly, vector<rgb>(lx, fon));
    double yp = double(y2 - y1 + 1) / ly;
    double xp = double(x2 - x1 + 1) / lx;
    if (_OUTT) if (_OUTT) cout << yp << ' ' << xp << endl;
    if (_OUTT) if (_OUTT) cout << y2 - y1 + 1 << ' ' << x2 - x1 + 1 << endl;
    if (_OUTT) if (_OUTT) cout << ly << ' ' << lx << endl;
    for (int y = 0; y < ly; y++) {
        double yn = y1 + yp * y;
        double ye = yn + yp;
        yn -= rasm;
        if (yn < 0) {
            yn = 0;
        }
        ye += rasm;
        if (ye > inn.size()) {
            ye = inn.size();
        }

        for (int x = 0; x < lx; x++) {
            double xn = x1 + xp * x;
            double xe = xn + xp;
            xn -= rasm;
            if (xn < 0) {
                xn = 0;
            }
            xe += rasm;
            if (xe > inn[0].size()) {
                xe = inn[0].size();
            }
            //if (_OUTT) if (_OUTT) cout <<y<<'f'<<x<< yn << ' ' << ye << ' ' << xn << ' ' << xe << endl;
            //txSetPixel(10 + x, 10 + y, RGB(inn[y][x].m[0], inn[y][x].m[1], inn[y][x].m[2]));
            ///
            double sum = 0, rg[3] = { 0,0,0 };

            for (int yy = yn; yy < ye; yy++) {
                double k = 1;
                if (yy < yn) {
                    k *= 1 - (yn - yy);
                }
                if (int(ye) == yy) {
                    k *= ye - yy;
                }
                //if (_OUTT) if (_OUTT) cout << "yyyyyyyy" << k << endl;
                for (int xx = xn; xx < xe; xx++) {
                    double k2 = k;
                    if (xx < xn) {
                        k2 *= 1 - (xn - xx);
                    }
                    if (int(xe) == xx) {
                        k2 *= xe - xx;
                    }
                    if (inn[yy][xx].p == 0) {
                        rg[0] += inn[yy][xx].m[0] * k2;
                        rg[1] += inn[yy][xx].m[1] * k2;
                        rg[2] += inn[yy][xx].m[2] * k2;
                        sum += k2;
                    }


                    //if (_OUTT) if (_OUTT) cout << "xxxxxxxxx" << k2 << endl;
                    //if (_OUTT) if (_OUTT) cout<<"ppppp" << yy << ' ' << xx <<' '<<k2*k << endl;

                }


            }
            if (sum > 0.00001) {
                out[y][x].p = 0;
                out[y][x].m[0] = rg[0] / sum;
                out[y][x].m[1] = rg[1] / sum;
                out[y][x].m[2] = rg[2] / sum;
            }
            else {
                out[y][x].m[0] = 255;
                out[y][x].m[1] = 0;
                out[y][x].m[2] = 0;
                out[y][x].p = 1;
            }
            //if (0/*out[y][x].p*/) {
            //    txSetPixel(400 + x, 100 + y, RGB(0, 0, 255));
            //}
            //else
            //{
            //    txSetPixel(400 + x, 100 + y, RGB(out[y][x].m[0], out[y][x].m[1], out[y][x].m[2]));
            //}
            //if (_OUTT) if (_OUTT) cout << x << ' ' << y << ' ' << sum << endl;


        }

    }
}

kord newpos(kord p, double angle) {
    return {
        p.x * cos(angle) - p.y * sin(angle),
        p.x * sin(angle) + p.y * cos(angle)
    };
}

void dpow(vector<vector<rgb>>& inn, vector<vector<rgb>>& out, double pw, double rasm = 0) {


    pw *= 3.14159265358979323846 / 180.0;

    int in_h = inn.size();
    int in_w = inn[0].size();
    kord mid = { in_w / 2.0, in_h / 2.0 };

    kord c1 = newpos({ -mid.x, -mid.y }, pw);
    kord c2 = newpos({ mid.x, -mid.y }, pw);
    kord c3 = newpos({ mid.x,  mid.y }, pw);
    kord c4 = newpos({ -mid.x,  mid.y }, pw);

    double max_x = max({ abs(c1.x), abs(c2.x), abs(c3.x), abs(c4.x) });
    double max_y = max({ abs(c1.y), abs(c2.y), abs(c3.y), abs(c4.y) });

    int out_w = ceil(max_x * 2.0) + 2 * rasm;
    int out_h = ceil(max_y * 2.0) + 2 * rasm;

    rgb fon = { 128,128,128,1 };
    out.assign(out_h, vector<rgb>(out_w, fon));

    kord mid2 = { out_w / 2.0, out_h / 2.0 };

    for (int y = 0; y < out_h; y++) {
        for (int x = 0; x < out_w; x++) {
            kord src = newpos({ x - mid2.x + 0.5, y - mid2.y + 0.5 }, -pw);
            double src_x = src.x + mid.x - 0.5;
            double src_y = src.y + mid.y - 0.5;

            if (src_x >= 0 && src_x < in_w - 1 && src_y >= 0 && src_y < in_h - 1) {
                int x1 = floor(src_x);
                int y1 = floor(src_y);
                int x2 = x1 + 1;
                int y2 = y1 + 1;

                double dx = src_x - x1;
                double dy = src_y - y1;

                rgb& p11 = inn[y1][x1];
                rgb& p21 = inn[y1][x2];
                rgb& p12 = inn[y2][x1];
                rgb& p22 = inn[y2][x2];

                for (int c = 0; c < 3; c++) {
                    double val = (1 - dx) * (1 - dy) * p11.m[c] +
                        dx * (1 - dy) * p21.m[c] +
                        (1 - dx) * dy * p12.m[c] +
                        dx * dy * p22.m[c];
                    out[y][x].m[c] = static_cast<unsigned char>(round(val));
                }
                if (p11.p || p21.p || p12.p || p22.p) {
                    out[y][x].p = 1;
                }
                else {
                    out[y][x].p = 0;
                }
            }
            else if (round(src_x) >= 0 && round(src_x) < in_w && round(src_y) >= 0 && round(src_y) < in_h) {
                out[y][x] = inn[round(src_y)][round(src_x)];
                //out[y][x].p = 0;
            }

        }
    }
}
void li(vector<vector<rgb>>& bm, double l, bool no_limit = 0) {
    if (no_limit == 0 && l < 0) l = 0;
    if (l > 1) {
        for (int y = 0; y < bm.size(); y++) {
            for (int x = 0; x < bm[y].size(); x++) {
                for (int i = 0; i < 3; i++)
                {
                    if (!bm[y][x].p)bm[y][x].m[i] = 255 - (255 - bm[y][x].m[i]) / l;
                }
            }
        }
    }
    else {
        for (int y = 0; y < bm.size(); y++) {
            for (int x = 0; x < bm[y].size(); x++) {
                for (int i = 0; i < 3; i++)
                {
                    if (!bm[y][x].p)bm[y][x].m[i] = bm[y][x].m[i] * l;
                }
            }
        }
    }
}
void ofo(vector<vector<rgb>>& bm, string fn) {
    if (bm.empty() || bm[0].empty()) return;

    int GGy = bm.size();
    int GGx = bm[0].size();
    int pad = (4 - (GGx * 3) % 4) % 4;
    int dataSize = (GGx * 3 + pad) * GGy;
    int fileSize = 54 + dataSize;

    unsigned char header[54] = { 0 };
    header[0] = 'B';
    header[1] = 'M';

    header[2] = fileSize;
    header[3] = fileSize >> 8;
    header[4] = fileSize >> 16;
    header[5] = fileSize >> 24;

    header[10] = 54;

    header[14] = 40;

    header[18] = GGx;
    header[19] = GGx >> 8;
    header[20] = GGx >> 16;
    header[21] = GGx >> 24;

    header[22] = GGy;
    header[23] = GGy >> 8;
    header[24] = GGy >> 16;
    header[25] = GGy >> 24;

    header[26] = 1;
    header[28] = 24;

    header[34] = dataSize;
    header[35] = dataSize >> 8;
    header[36] = dataSize >> 16;
    header[37] = dataSize >> 24;

    ofstream f(fn, std::ios::binary);
    f.write((char*)header, 54);

    char padBytes[3] = { 0, 0, 0 };

    for (int y = GGy - 1; y >= 0; y--) {
        for (int x = 0; x < GGx; x++) {
            char cl[3];
            cl[0] = bm[y][x].m[2];
            cl[1] = bm[y][x].m[1];
            cl[2] = bm[y][x].m[0];
            f.write(cl, 3);
        }
        if (pad > 0) {
            f.write(padBytes, pad);
        }
    }

    f.close();
}
vector<string> get_files(string folder_path) {
    vector<string> files;

    for (const auto& entry : fs::directory_iterator(folder_path)) {

        files.push_back(entry.path().stem().filename().string());

    }

    return files;
}
kord lv(vector<vector<rgb>>& m) {
    int x = 0, y = 0;
    for (y; y < m.size(); y++) {
        for (int ix = 0; ix < m[0].size(); ix++) {
            if (!m[y][ix].p) {
                for (x; x < m[0].size(); x++) {
                    for (int iy = y; iy < m.size(); iy++) {
                        if (!m[iy][x].p) {
                            if (_OUTT) cout << int(m[iy][x].m[0]) << ' ' << int(m[iy][x].m[1]) << ' ' << int(m[iy][x].m[2]) << ' ' << endl;
                            kord k = { x,y };
                            return k;
                        }
                    }
                }
                kord k = { m[0].size() - 1,y };
                return k;
            }
        }
    }
    kord k = { m[0].size() - 1,m.size() - 1 };
    if (_OUTT) cout << 1455;
    return k;
}
kord pn(vector<vector<rgb>>& m) {
    int x = m[0].size() - 1, y = m.size() - 1;
    for (y; y >= 0; y--) {
        for (int ix = 0; ix < m[0].size(); ix++) {
            if (!m[y][ix].p) {
                for (x; x >= 0; x--) {
                    for (int iy = y; iy >= 0; iy--) {
                        if (!m[iy][x].p) {
                            if (_OUTT) cout << int(m[iy][x].m[0]) << ' ' << int(m[iy][x].m[1]) << ' ' << int(m[iy][x].m[2]) << ' ' << endl;
                            kord k = { x,y };
                            return k;
                        }
                    }
                }
                kord k = { 0,y };
                return k;
            }
        }
    }
    kord k = { 0,0 };
    if (_OUTT) cout << 1455;
    return k;
}

int main()
{
    #ifdef _WIN32
    txCreateWindow(1500, 900);
    #endif


    vector<vector<rgb>> m, m2, m3, m4, m5, sr, pp, pp2, ttt, cpp;

    //string folder = "dataset\\raw";
    string folder_out = "dataset" PATH_SEP "raw50" PATH_SEP;

    //vector<string> fb = get_files(folder);



    map<string, map<string, vector<string>>> dt;
    ifstream inn("dataset" PATH_SEP "HAM10000_metadata.csv");
    string s;
    stringstream aaa;
    getline(inn, s);
    for (int ii = 2; ii <= 10016; ii++) {
        getline(inn, s);
        //if (_OUTT) cout << endl << s << endl << endl;
        aaa.clear();
        aaa.str(s);
        string s1[3];
        for (int i = 0; i < 3; i++) {
            getline(aaa, s1[i], ',');

        }

        if (ii % 100 == 0)if (_OUTT) cout << ii / 100 << endl;
        dt[s1[2]][s1[0]].push_back(s1[1]);
        //if (_OUTT) cout << s1[2] << endl;
    }
    inn.close();
    if (_OUTT) cout << 123456 << endl;

    for (auto it = dt.begin(); it != dt.end(); it++) {
        int i50 = 50;
        //if (_OUTT) cout << it->first << endl;

        vector<string> vv = get_files(folder_out + it->first);

        for (string ham : vv) {
            if (_OUTT) cout << ham << endl;
            //int id = rand() % ham->second.size();
            int id = 0;
            cout << 50 - i50 << ' ' << folder_out + it->first + PATH_SEP_CHAR + ham + ".bmp" << endl;
            of(m, (folder_out + it->first + PATH_SEP_CHAR + ham + ".bmp"), 0);
            //ofo(m, folder_out + it->first + '\\' + ham->second[id] + ".bmp");
            if (_OUTT) cout << m.size() << ' ' << m[0].size() << endl;
            square(m);
            //int x = m[0].size(), y = m.size();


            vector<int>d = { 0,20,90,108,180,196,270,284 };
            vector<float>dd = { 0.5,1,1.5 };

            //pri(m);
            //string nm = "www.y4m";
            //prh(224, 224, 10, nm);

            for (float q1 : dd) {
                m3 = m;
                li(m3, q1);

                for (int q2 : d) {



                    m2 = m3;
                    dpow(m3, m2, q2, 0);

                    for (int iy = 0; iy < m2.size(); iy++) {
                        for (int ix = 0; ix < m2[0].size(); ix++) {
                            if (m2[iy][ix].p) {
                                m2[iy][ix].m[0] = 0;
                                m2[iy][ix].m[1] = 255;
                                m2[iy][ix].m[2] = 0;

                            }
                        }
                    }




                    kord ll = lv(m2), lp = pn(m2);;
                    ///pri(m3);
                    //if (_OUTT) cout << endl << 'l' << ll.x << ' ' << ll.y << 'p';
                    //if (_OUTT) cout << lp.x << ' ' << lp.y << endl;

                    int t1 = min({ ll.x,ll.y });
                    int t2 = max({ lp.x,lp.y });






                    obr(m2, pp, t1, t1, t2, t2, 224, 224, 0);
                    s = char('0' + int(q1)); s += char('0' + int(q1 * 10) % 10); s += '_'; s += char('0' + q2 / 100 % 10); s += char('0' + q2 / 10 % 10); s += char('0' + q2 % 10);
                    //pri(pp);
                    //kadd(pp, nm);
                    //kadd(pp, nm);
                    //kadd(pp, nm);
                    //kadd(pp, nm);
                    //kadd(pp, nm);

                    //pri(pp);



                    pri(pp);
                    ofo(pp, "dataset" PATH_SEP "data2" + PATH_SEP_CHAR  + it->first + PATH_SEP_CHAR + ham + "_" + s + ".bmp");

                }

            }
            i50--;



        }
    }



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


    if (_OUTT) cout << 199996 << endl;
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



