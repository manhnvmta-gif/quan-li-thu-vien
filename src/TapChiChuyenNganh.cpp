#include "TapChiChuyenNganh.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

TapChiChuyenNganh::TapChiChuyenNganh(string ma, string ten, string tacGia,
                                     string theLoai, int nam, double gia, int ky, int tap,
                                     string ma_issn, string nganh)
    : TaiLieu{move(ma), move(ten), move(tacGia), move(theLoai), nam, gia},
      soKy{ky}, tapSo{tap}, issn{move(ma_issn)}, chuyenNganh{move(nganh)} {}

void TapChiChuyenNganh::hienThi(ostream& os) const {
    hienThiChung(os);
    os << "[Tap chi] So " << soKy << ", tap " << tapSo << ", ISSN " << issn << ", nganh "
       << chuyenNganh << '\n';
}

double TapChiChuyenNganh::tinhPhiMuon(int soNgay) const { return soNgay * PHI_MOI_NGAY; }

void TapChiChuyenNganh::nhap(istream& is) {
    TaiLieu::nhap(is);
    soKy = nhapSoNguyen(is, "  So ky: ", 1, 1000);
    tapSo = nhapSoNguyen(is, "  Tap so: ", 1, 1000);
    issn = nhapChuoi(is, "  ISSN: ");
    chuyenNganh = nhapChuoi(is, "  Chuyen nganh: ");
}

void TapChiChuyenNganh::ghiFile(ostream& os) const {
    TaiLieu::ghiFile(os);
    os << '|' << soKy << '|' << tapSo << '|' << issn << '|' << chuyenNganh;
}

void TapChiChuyenNganh::docFile(istream& is) {
    TaiLieu::docFile(is);
    soKy = docSoNguyen(is);
    tapSo = docSoNguyen(is);
    issn = docTruong(is);
    chuyenNganh = docTruong(is);
}
