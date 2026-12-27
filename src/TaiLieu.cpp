#include "TaiLieu.h"
#include <iomanip>
#include "Date.h"
#include "Exceptions.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

TaiLieu::TaiLieu(string ma, string ten, string tg, string tl, int nam,
                 double g, int luotMuon)
    : maTaiLieu{move(ma)}, tenTaiLieu{move(ten)}, tacGia{move(tg)},
      theLoai{move(tl)}, namXuatBan{nam}, gia{g}, soLanMuon{luotMuon} {
    if (gia < 0) throw DuLieuKhongHopLeException{"Gia tai lieu khong duoc am"};
}

void TaiLieu::setGia(double giaMoi) {
    if (giaMoi < 0) throw DuLieuKhongHopLeException{"Gia tai lieu khong duoc am"};
    gia = lamTronTien(giaMoi);
}

void TaiLieu::nhap(istream& is) {
    if (maTaiLieu.empty())   // ma da duoc dat truoc (khi them/sua) thi khong hoi lai
        maTaiLieu = nhapMa(is, "  Ma tai lieu: ");
    tenTaiLieu = nhapChuoi(is, "  Ten tai lieu: ");
    tacGia = nhapChuoi(is, "  Tac gia: ");
    theLoai = nhapChuoi(is, "  The loai: ");
    namXuatBan = nhapSoNguyen(is, "  Nam xuat ban: ", 1450, Date::homNay().getNam());
    gia = lamTronTien(nhapSoThuc(is, "  Gia (VND): ", 0, 1e9));
}

void TaiLieu::ghiFile(ostream& os) const {
    os << maTaiLieu << '|' << tenTaiLieu << '|' << tacGia << '|' << theLoai << '|'
       << namXuatBan << '|' << static_cast<long long>(gia) << '|' << soLanMuon;
}

void TaiLieu::docFile(istream& is) {
    maTaiLieu = docTruong(is);
    tenTaiLieu = docTruong(is);
    tacGia = docTruong(is);
    theLoai = docTruong(is);
    namXuatBan = docSoNguyen(is);
    gia = lamTronTien(docSoThuc(is));
    soLanMuon = docSoNguyen(is);
    if (maTaiLieu.empty()) throw DuLieuKhongHopLeException{"Thieu ma tai lieu"};
}

void TaiLieu::inTieuDe(ostream& os) {
    os << left << setw(8) << "Ma" << setw(31) << "Ten tai lieu" << setw(21)
       << "Tac gia" << setw(6) << "Nam" << right << setw(10) << "Gia"
       << setw(6) << "Muon" << "  " << left << "Chi tiet\n"
       << string(110, '-') << '\n';
}

void TaiLieu::hienThiChung(ostream& os) const {
    os << left << setw(8) << maTaiLieu << setw(31) << catNgan(tenTaiLieu, 30)
       << setw(21) << catNgan(tacGia, 20) << setw(6) << namXuatBan << right
       << setw(10) << tien(gia) << setw(6) << soLanMuon << "  " << left;
}
