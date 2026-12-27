#pragma once
#include <memory>
#include <string>
#include <vector>
#include "NguoiDung.h"

class BanSaoTaiLieu;   // khai bao truoc, tranh include vong

class NhanVien : public NguoiDung {
    std::string chucVu;
    double luong{0.0};
    int soGiaoDich{0};    // so luot muon/tra da xu ly
public:
    NhanVien() = default;
    NhanVien(std::string ma, std::string hoTen, std::string sdt,
             std::string chucVu, double luong);

    void hienThi(std::ostream& os) const override;
    std::string getVaiTro() const override { return "Nhan vien"; }
    void nhap(std::istream& is) override;

    void xuLyMuonTra() noexcept { ++soGiaoDich; }
    void kiemKeKho(std::ostream& os, const std::vector<std::unique_ptr<BanSaoTaiLieu>>& dsBanSao) const;

    int getSoGiaoDich() const noexcept { return soGiaoDich; }
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
};
