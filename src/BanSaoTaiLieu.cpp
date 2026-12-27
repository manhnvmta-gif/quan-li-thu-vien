#include "BanSaoTaiLieu.h"
#include <iomanip>
#include "Exceptions.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

BanSaoTaiLieu::BanSaoTaiLieu(string ma, string maTL, string tt, string vt)
    : maBanSao{move(ma)}, maTaiLieu{move(maTL)}, tinhTrang{move(tt)},
      viTriKe{move(vt)} {}

void BanSaoTaiLieu::capNhatTrangThai(const string& tt) {
    if (tt != SAN_SANG && tt != DANG_MUON && tt != MAT && tt != BAO_TRI)
        throw DuLieuKhongHopLeException{"Trang thai ban sao khong hop le: " + tt};
    trangThai = tt;
}

void BanSaoTaiLieu::nhap(istream& is) {
    maBanSao = nhapMa(is, "  Ma ban sao: ");
    maTaiLieu = nhapChuoi(is, "  Thuoc ma tai lieu: ");
    tinhTrang = nhapChuoi(is, "  Tinh trang (Tot/Kha/Cu/Hong): ");
    viTriKe = nhapChuoi(is, "  Vi tri ke: ");
    trangThai = SAN_SANG;
}

void BanSaoTaiLieu::inTieuDe(ostream& os) {
    os << left << setw(10) << "Ma BS" << setw(10) << "Ma TL" << setw(12)
       << "Trang thai" << setw(10) << "Tinh trang" << "Vi tri\n"
       << string(55, '-') << '\n';
}

void BanSaoTaiLieu::hienThi(ostream& os) const {
    os << left << setw(10) << maBanSao << setw(10) << maTaiLieu << setw(12)
       << trangThai << setw(10) << tinhTrang << viTriKe << '\n';
}

void BanSaoTaiLieu::ghiFile(ostream& os) const {
    os << maBanSao << '|' << maTaiLieu << '|' << trangThai << '|' << tinhTrang << '|' << viTriKe;
}

void BanSaoTaiLieu::docFile(istream& is) {
    maBanSao = docTruong(is);
    maTaiLieu = docTruong(is);
    capNhatTrangThai(docTruong(is));
    tinhTrang = docTruong(is);
    viTriKe = docTruong(is);
    if (maBanSao.empty()) throw DuLieuKhongHopLeException{"Thieu ma ban sao"};
}
