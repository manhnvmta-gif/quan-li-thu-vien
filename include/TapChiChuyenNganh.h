#pragma once
#include "TaiLieu.h"

class TapChiChuyenNganh : public TaiLieu {
    int soKy{1};
    int tapSo{1};
    std::string issn;
    std::string chuyenNganh;
public:
    static constexpr double PHI_MOI_NGAY = 1500;

    TapChiChuyenNganh() = default;
    TapChiChuyenNganh(std::string ma, std::string ten, std::string tacGia, std::string theLoai,
                      int nam, double gia, int soKy, int tapSo, std::string issn,
                      std::string chuyenNganh);

    void hienThi(std::ostream& os) const override;
    double tinhPhiMuon(int soNgay) const override;
    std::string getLoai() const override { return "TapChiChuyenNganh"; }
    void nhap(std::istream& is) override;
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
};
