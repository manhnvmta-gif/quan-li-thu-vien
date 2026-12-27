#include "NguoiDung.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include "Exceptions.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

namespace {
bool sdtHopLe(const string& s) {
    return s.size() >= 9 && s.size() <= 11 &&
           all_of(s.begin(), s.end(), [](unsigned char c) { return isdigit(c); });
}
}  // namespace

NguoiDung::NguoiDung(string m, string ten, string s)
    : ma{move(m)}, hoTen{move(ten)} {
    setSdt(s);
}

void NguoiDung::setSdt(const string& s) {
    if (!sdtHopLe(s)) throw DuLieuKhongHopLeException{"So dien thoai khong hop le: " + s};
    sdt = s;
}

void NguoiDung::nhap(istream& is) {
    ma = nhapMa(is, "  Ma: ");
    hoTen = nhapChuoi(is, "  Ho ten: ");
    while (true) {   // nhap lai den khi hop le, dung ngoai le de bao loi
        try {
            setSdt(nhapChuoi(is, "  So dien thoai: "));
            break;
        } catch (const DuLieuKhongHopLeException& e) {
            cout << "  -> " << e.what() << '\n';
        }
    }
}

void NguoiDung::hienThiChung(ostream& os) const {
    os << left << setw(7) << ma << setw(22) << catNgan(hoTen, 21) << setw(13)
       << sdt;
}

void NguoiDung::ghiFile(ostream& os) const {
    os << ma << '|' << hoTen << '|' << sdt;
}

void NguoiDung::docFile(istream& is) {
    ma = docTruong(is);
    hoTen = docTruong(is);
    setSdt(docTruong(is));
    if (ma.empty()) throw DuLieuKhongHopLeException{"Thieu ma nguoi dung"};
}
