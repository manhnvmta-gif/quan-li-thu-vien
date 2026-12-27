#include "PhieuMuon.h"
#include <algorithm>
#include <iomanip>
#include "ChinhSachPhat.h"
#include "Date.h"
#include "Exceptions.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

PhieuMuon::PhieuMuon(string mp, string dg, string bs, string nv,
                     string ngay, string han, double phi)
    : maPhieu{move(mp)}, maDocGia{move(dg)}, maBanSao{move(bs)},
      maNhanVien{move(nv)}, ngayMuon{move(ngay)}, hanTra{move(han)},
      phiMuon{lamTronTien(phi)} {}

int PhieuMuon::tinhSoNgayQuaHan() const {
    Date han = Date::tuChuoi(hanTra);
    Date moc = ngayTraThucTe.empty() ? Date::homNay() : Date::tuChuoi(ngayTraThucTe);
    return max(0, moc - han);   // dung operator- cua Date
}

double PhieuMuon::tinhTienPhat(const IChinhSachPhat& chinhSach, double giaTaiLieu) const {
    return lamTronTien(chinhSach.tinhPhat(tinhSoNgayQuaHan(), giaTaiLieu));
}

void PhieuMuon::xacNhanTraSach() {
    if (!dangMuon()) throw ThuVienException{"Phieu " + maPhieu + " khong o trang thai dang muon"};
    ngayTraThucTe = Date::homNay().toString();
    trangThai = DA_TRA;
}

double PhieuMuon::xuLyMatSach(const IChinhSachPhat& chinhSach, double giaTaiLieu) {
    if (!dangMuon()) throw ThuVienException{"Phieu " + maPhieu + " khong o trang thai dang muon"};
    ngayTraThucTe = Date::homNay().toString();
    double tien = lamTronTien(HE_SO_BOI_THUONG * giaTaiLieu) + tinhTienPhat(chinhSach, giaTaiLieu);
    trangThai = MAT_SACH;
    return tien;
}

void PhieuMuon::inTieuDe(ostream& os) {
    os << left << setw(8) << "Phieu" << setw(7) << "DG" << setw(7) << "BS"
       << setw(7) << "NV" << setw(12) << "Ngay muon" << setw(12) << "Han tra"
       << setw(12) << "Ngay tra" << setw(12) << "Trang thai" << setw(12) << "Phi muon" << "Qua han\n"
       << string(98, '-') << '\n';
}

void PhieuMuon::hienThi(ostream& os) const {
    os << left << setw(8) << maPhieu << setw(7) << maDocGia << setw(7)
       << maBanSao << setw(7) << maNhanVien << setw(12) << ngayMuon << setw(12)
       << hanTra << setw(12) << (ngayTraThucTe.empty() ? "-" : ngayTraThucTe)
       << setw(12) << trangThai << setw(12) << tien(phiMuon);
    int quaHan = tinhSoNgayQuaHan();
    os << (quaHan > 0 ? to_string(quaHan) + " ngay" : "-") << '\n';
}

void PhieuMuon::ghiFile(ostream& os) const {
    os << maPhieu << '|' << maDocGia << '|' << maBanSao << '|' << maNhanVien << '|' << ngayMuon
       << '|' << hanTra << '|' << ngayTraThucTe << '|' << trangThai
       << '|' << static_cast<long long>(phiMuon);
}

void PhieuMuon::docFile(istream& is) {
    maPhieu = docTruong(is);
    maDocGia = docTruong(is);
    maBanSao = docTruong(is);
    maNhanVien = docTruong(is);
    ngayMuon = docTruong(is);
    hanTra = docTruong(is);
    ngayTraThucTe = docTruong(is);
    trangThai = docTruong(is);
    // Truong them sau: file cu khong co -> coi nhu 0
    string phi = docTruong(is);
    istringstream ssPhi{phi};
    phiMuon = phi.empty() ? 0.0 : lamTronTien(docSoThuc(ssPhi));
    // Kiem tra du lieu ngay ngay khi doc (nem ngoai le neu sai)
    Date::tuChuoi(ngayMuon);
    Date::tuChuoi(hanTra);
    if (!ngayTraThucTe.empty()) Date::tuChuoi(ngayTraThucTe);
    if (trangThai != DANG_MUON && trangThai != DA_TRA && trangThai != MAT_SACH)
        throw DuLieuKhongHopLeException{"Trang thai phieu khong hop le: " + trangThai};
}
