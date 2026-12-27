#include "SachThamKhao.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

SachThamKhao::SachThamKhao(string ma, string ten, string tacGia,
                           string theLoai, int nam, double gia, string lv,
                           string nn)
    : TaiLieu{move(ma), move(ten), move(tacGia), move(theLoai), nam, gia},
      linhVuc{move(lv)}, ngonNgu{move(nn)} {}

void SachThamKhao::hienThi(ostream& os) const {
    hienThiChung(os);
    os << "[Tham khao] Linh vuc: " << linhVuc << ", ngon ngu: " << ngonNgu << '\n';
}

double SachThamKhao::tinhPhiMuon(int soNgay) const {
    double phi = soNgay * PHI_MOI_NGAY;
    if (chuThuong(ngonNgu) != "tieng viet") phi *= HE_SO_NGOAI_VAN;
    return phi;
}

void SachThamKhao::nhap(istream& is) {
    TaiLieu::nhap(is);
    linhVuc = nhapChuoi(is, "  Linh vuc: ");
    ngonNgu = nhapChuoi(is, "  Ngon ngu (vd: Tieng Viet, Tieng Anh): ");
}

void SachThamKhao::ghiFile(ostream& os) const {
    TaiLieu::ghiFile(os);
    os << '|' << linhVuc << '|' << ngonNgu;
}

void SachThamKhao::docFile(istream& is) {
    TaiLieu::docFile(is);
    linhVuc = docTruong(is);
    ngonNgu = docTruong(is);
}
