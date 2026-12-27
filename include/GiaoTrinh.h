#pragma once
#include "TaiLieu.h"

class GiaoTrinh : public TaiLieu {
    std::string monHoc;
    int lanTaiBan{1};
public:
    static constexpr double PHI_MOI_NGAY = 1000;   // giao trinh duoc uu dai

    GiaoTrinh() = default;
    GiaoTrinh(std::string ma, std::string ten, std::string tacGia, std::string theLoai,
              int nam, double gia, std::string monHoc, int lanTaiBan);

    void hienThi(std::ostream& os) const override;
    double tinhPhiMuon(int soNgay) const override;
    std::string getLoai() const override { return "GiaoTrinh"; }
    void nhap(std::istream& is) override;
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
};
