#include "TienIch.h"
#include <cctype>
#include <cmath>
#include "Exceptions.h"

using namespace std;

namespace tienich {

string trim(const string& s) {
    auto dau = s.find_first_not_of(" \t\r\n");
    if (dau == string::npos) return "";
    auto cuoi = s.find_last_not_of(" \t\r\n");
    return s.substr(dau, cuoi - dau + 1);
}

string chuThuong(string s) {
    transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

vector<string> tach(const string& s, char kyTu) {
    vector<string> kq;
    istringstream ss{s};
    string phan;
    while (getline(ss, phan, kyTu))
        if (!trim(phan).empty()) kq.push_back(trim(phan));
    return kq;
}

string noi(const vector<string>& ds, char kyTu) {
    string kq;
    for (size_t i = 0; i < ds.size(); ++i) {
        if (i) kq += kyTu;
        kq += ds[i];
    }
    return kq;
}

string catNgan(const string& s, size_t doDai) {
    return s.size() <= doDai ? s : s.substr(0, doDai - 2) + "..";
}

string tien(double soTien) {
    long long n = static_cast<long long>(soTien + (soTien >= 0 ? 0.5 : -0.5));
    bool am = n < 0;
    string so = to_string(am ? -n : n);
    for (int i = static_cast<int>(so.size()) - 3; i > 0; i -= 3) so.insert(i, ".");
    return (am ? "-" : "") + so + "d";
}

double lamTronTien(double soTien) { return round(soTien); }

string nhapChuoi(istream& is, const string& loiNhac, bool choPhepRong) {
    while (true) {
        cout << loiNhac;
        string s;
        if (!getline(is, s)) throw KetThucNhapException{};
        s = trim(s);
        if (s.find('|') != string::npos) {
            cout << "  -> Khong duoc chua ky tu '|', nhap lai.\n";
            continue;
        }
        if (!s.empty() || choPhepRong) return s;
        cout << "  -> Khong duoc de trong, nhap lai.\n";
    }
}

string nhapMa(istream& is, const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(is, loiNhac);
        if (all_of(s.begin(), s.end(),
                   [](unsigned char c) { return isalnum(c) || c == '-' || c == '_'; }))
            return s;
        cout << "  -> Ma chi gom chu khong dau, so, '-' va '_', nhap lai.\n";
    }
}

int nhapSoNguyen(istream& is, const string& loiNhac, int min, int max) {
    while (true) {
        string s = nhapChuoi(is, loiNhac);
        try {
            size_t viTri;
            int v = stoi(s, &viTri);
            if (viTri != s.size()) throw invalid_argument{s};
            if (v < min || v > max) {
                cout << "  -> Gia tri phai trong khoang [" << min << ", " << max << "].\n";
                continue;
            }
            return v;
        } catch (const logic_error&) {   // invalid_argument & out_of_range
            cout << "  -> Khong phai so nguyen hop le, nhap lai.\n";
        }
    }
}

double nhapSoThuc(istream& is, const string& loiNhac, double min, double max) {
    while (true) {
        string s = nhapChuoi(is, loiNhac);
        try {
            size_t viTri;
            double v = stod(s, &viTri);
            // stod chap nhan "nan"/"inf": phai loai, vi moi phep so sanh voi NaN deu sai
            if (viTri != s.size() || !isfinite(v)) throw invalid_argument{s};
            if (v < min || v > max) {
                cout << "  -> Gia tri phai trong khoang [" << min << ", " << max << "].\n";
                continue;
            }
            return v;
        } catch (const logic_error&) {
            cout << "  -> Khong phai so hop le, nhap lai.\n";
        }
    }
}

bool xacNhan(istream& is, const string& loiNhac) {
    while (true) {
        string s = chuThuong(nhapChuoi(is, loiNhac + " (y/n): "));
        if (s == "y" || s == "yes" || s == "c" || s == "co") return true;
        if (s == "n" || s == "no" || s == "k" || s == "khong") return false;
    }
}

string docTruong(istream& is) {
    string s;
    getline(is, s, '|');
    return trim(s);
}

int docSoNguyen(istream& is) {
    string s = docTruong(is);
    try {
        size_t viTri;
        int v = stoi(s, &viTri);
        if (viTri != s.size() || v < 0) throw invalid_argument{s};
        return v;
    } catch (const logic_error&) {
        throw DuLieuKhongHopLeException{"Truong so nguyen khong hop le: '" + s + "'"};
    }
}

double docSoThuc(istream& is) {
    string s = docTruong(is);
    try {
        size_t viTri;
        double v = stod(s, &viTri);
        if (viTri != s.size() || !isfinite(v) || v < 0) throw invalid_argument{s};
        return v;
    } catch (const logic_error&) {
        throw DuLieuKhongHopLeException{"Truong so thuc khong hop le: '" + s + "'"};
    }
}

}  // namespace tienich
