#pragma once
#include <string>
#include <vector>
#include "NguoiDung.h"

class DocGia : public NguoiDung {
    std::vector<std::string> dsMaBanSaoMuon;
    double tienPhatNo{0.0};
public:
    static constexpr int MAX_MUON = 5;            // so cuon toi da duoc muon cung luc
    static constexpr double NO_TOI_DA = 50000;    // no vuot muc nay thi khong cho muon

    DocGia() = default;
    DocGia(std::string ma, std::string hoTen, std::string sdt);

    void hienThi(std::ostream& os) const override;
    std::string getVaiTro() const override { return "Doc gia"; }

    int soSachDangMuon() const noexcept { return static_cast<int>(dsMaBanSaoMuon.size()); }
    bool daMuon(const std::string& maBanSao) const;
    bool coTheMuonThem() const noexcept;
    void themSachMuon(const std::string& maBanSao);   // nem ngoai le neu vuot gioi han
    void xoaSachMuon(const std::string& maBanSao);
    void themNoPhat(double soTien);
    void dongTienPhat(double soTien);                 // nem ngoai le neu so tien sai

    double getTienPhatNo() const noexcept { return tienPhatNo; }
    const std::vector<std::string>& getDsMaBanSaoMuon() const noexcept { return dsMaBanSaoMuon; }

    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
};
