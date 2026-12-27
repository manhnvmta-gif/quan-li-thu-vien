#pragma once
#include "TaiLieu.h"

class SachThamKhao : public TaiLieu {
    std::string linhVuc;
    std::string ngonNgu;
public:
    static constexpr double PHI_MOI_NGAY = 2000;
    static constexpr double HE_SO_NGOAI_VAN = 1.5;  // sach ngoai van dat hon

    SachThamKhao() = default;
    SachThamKhao(std::string ma, std::string ten, std::string tacGia, std::string theLoai,
                 int nam, double gia, std::string linhVuc, std::string ngonNgu);

    void hienThi(std::ostream& os) const override;
    double tinhPhiMuon(int soNgay) const override;
    std::string getLoai() const override { return "SachThamKhao"; }
    void nhap(std::istream& is) override;
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
};
