#include "NhanVien.h"
#include <map>
#include "BanSaoTaiLieu.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

NhanVien::NhanVien(string ma, string hoTen, string sdt,
                   string cv, double l)
    : NguoiDung{move(ma), move(hoTen), move(sdt)},
      chucVu{move(cv)}, luong{l} {}

void NhanVien::hienThi(ostream& os) const {
    hienThiChung(os);
    os << chucVu << " | Luong: " << tien(luong) << " | Da xu ly: " << soGiaoDich << " luot\n";
}

void NhanVien::nhap(istream& is) {
    NguoiDung::nhap(is);
    chucVu = nhapChuoi(is, "  Chuc vu: ");
    luong = lamTronTien(nhapSoThuc(is, "  Luong (VND): ", 0, 1e10));
}

void NhanVien::kiemKeKho(ostream& os,
                         const vector<unique_ptr<BanSaoTaiLieu>>& dsBanSao) const {
    map<string, int> demTheoTrangThai;
    for (const auto& bs : dsBanSao) ++demTheoTrangThai[bs->getTrangThai()];
    os << "Bien ban kiem ke kho - nguoi kiem ke: " << hoTen << " (" << ma << ")\n";
    os << "  Tong so ban sao: " << dsBanSao.size() << '\n';
    for (const auto& [trangThai, so] : demTheoTrangThai)
        os << "  - " << trangThai << ": " << so << '\n';
}

void NhanVien::ghiFile(ostream& os) const {
    NguoiDung::ghiFile(os);
    os << '|' << chucVu << '|' << static_cast<long long>(luong) << '|' << soGiaoDich;
}

void NhanVien::docFile(istream& is) {
    NguoiDung::docFile(is);
    chucVu = docTruong(is);
    luong = lamTronTien(docSoThuc(is));
    soGiaoDich = docSoNguyen(is);
}
