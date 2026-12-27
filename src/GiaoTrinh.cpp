#include "GiaoTrinh.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

GiaoTrinh::GiaoTrinh(string ma, string ten, string tacGia, string theLoai,
                     int nam, double gia, string mon, int taiBan)
    : TaiLieu{move(ma), move(ten), move(tacGia), move(theLoai), nam, gia},
      monHoc{move(mon)}, lanTaiBan{taiBan} {}

void GiaoTrinh::hienThi(ostream& os) const {
    hienThiChung(os);
    os << "[Giao trinh] Mon: " << monHoc << ", tai ban lan " << lanTaiBan << '\n';
}

double GiaoTrinh::tinhPhiMuon(int soNgay) const { return soNgay * PHI_MOI_NGAY; }

void GiaoTrinh::nhap(istream& is) {
    TaiLieu::nhap(is);   // goi lai phan chung cua lop cha
    monHoc = nhapChuoi(is, "  Mon hoc: ");
    lanTaiBan = nhapSoNguyen(is, "  Lan tai ban: ", 1, 100);
}

void GiaoTrinh::ghiFile(ostream& os) const {
    TaiLieu::ghiFile(os);
    os << '|' << monHoc << '|' << lanTaiBan;
}

void GiaoTrinh::docFile(istream& is) {
    TaiLieu::docFile(is);
    monHoc = docTruong(is);
    lanTaiBan = docSoNguyen(is);
}
