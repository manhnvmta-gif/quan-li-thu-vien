#include "DocGia.h"
#include <algorithm>
#include "Exceptions.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

DocGia::DocGia(string ma, string hoTen, string sdt)
    : NguoiDung{move(ma), move(hoTen), move(sdt)} {}

void DocGia::hienThi(ostream& os) const {
    hienThiChung(os);
    os << "Muon " << soSachDangMuon() << "/" << MAX_MUON;
    if (!dsMaBanSaoMuon.empty()) os << " (" << noi(dsMaBanSaoMuon, ',') << ")";
    os << " | No phat: " << tien(tienPhatNo) << '\n';
}

bool DocGia::daMuon(const string& maBanSao) const {
    return find(dsMaBanSaoMuon.begin(), dsMaBanSaoMuon.end(), maBanSao) !=
           dsMaBanSaoMuon.end();
}

bool DocGia::coTheMuonThem() const noexcept {
    return soSachDangMuon() < MAX_MUON && tienPhatNo <= NO_TOI_DA;
}

void DocGia::themSachMuon(const string& maBanSao) {
    if (soSachDangMuon() >= MAX_MUON)
        throw VuotGioiHanMuonException{ma, soSachDangMuon(), MAX_MUON};
    if (tienPhatNo > NO_TOI_DA) throw DocGiaNoPhatException{ma, tienPhatNo};
    if (daMuon(maBanSao)) throw ThuVienException{"Doc gia da muon ban sao " + maBanSao};
    dsMaBanSaoMuon.push_back(maBanSao);
}

void DocGia::xoaSachMuon(const string& maBanSao) {
    // Thanh ngu remove + erase (Bai 9.3.12)
    dsMaBanSaoMuon.erase(remove(dsMaBanSaoMuon.begin(), dsMaBanSaoMuon.end(), maBanSao),
                         dsMaBanSaoMuon.end());
}

void DocGia::themNoPhat(double soTien) {
    if (soTien < 0) throw DuLieuKhongHopLeException{"Tien phat khong duoc am"};
    tienPhatNo += lamTronTien(soTien);
}

void DocGia::dongTienPhat(double soTien) {
    soTien = lamTronTien(soTien);
    if (soTien <= 0) throw DuLieuKhongHopLeException{"So tien dong phai lon hon 0"};
    if (soTien > tienPhatNo)
        throw DuLieuKhongHopLeException{"So tien dong (" + tien(soTien) +
                                        ") lon hon so no (" + tien(tienPhatNo) + ")"};
    tienPhatNo -= soTien;
}

void DocGia::ghiFile(ostream& os) const {
    NguoiDung::ghiFile(os);
    os << '|' << static_cast<long long>(tienPhatNo) << '|' << noi(dsMaBanSaoMuon, ',');
}

void DocGia::docFile(istream& is) {
    NguoiDung::docFile(is);
    tienPhatNo = lamTronTien(docSoThuc(is));
    dsMaBanSaoMuon = tach(docTruong(is), ',');
}
