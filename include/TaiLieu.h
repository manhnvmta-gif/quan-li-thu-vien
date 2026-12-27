#pragma once
// ============================================================
//  TaiLieu.h - Lop TRUU TUONG goc cua cay tai lieu (Bai 5, 6)
//  Da ke thua 2 interface: ILuuTru + IHienThi
// ============================================================
#include <string>
#include "Interfaces.h"

class TaiLieu : public ILuuTru, public IHienThi {
protected:
    std::string maTaiLieu;
    std::string tenTaiLieu;
    std::string tacGia;
    std::string theLoai;
    int namXuatBan{0};
    double gia{0.0};
    int soLanMuon{0};

    void hienThiChung(std::ostream& os) const;   // phan chung, lop con goi lai

public:
    TaiLieu() = default;
    TaiLieu(std::string ma, std::string ten, std::string tacGia, std::string theLoai,
            int namXuatBan, double gia, int soLanMuon = 0);
    virtual ~TaiLieu() = default;                 // HUY AO - bat buoc khi co da hinh

    // ---- Ham thuan ao -> TaiLieu la lop truu tuong ----
    void hienThi(std::ostream& os) const override = 0;
    virtual double tinhPhiMuon(int soNgay) const = 0;
    virtual std::string getLoai() const = 0;

    // ---- Ham ao co cai dat mac dinh, lop con mo rong ----
    virtual void nhap(std::istream& is);
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;

    static void inTieuDe(std::ostream& os);

    // ---- getters / setters ----
    const std::string& getMaTaiLieu() const noexcept { return maTaiLieu; }
    const std::string& getTenTaiLieu() const noexcept { return tenTaiLieu; }
    const std::string& getTacGia() const noexcept { return tacGia; }
    const std::string& getTheLoai() const noexcept { return theLoai; }
    int getNamXuatBan() const noexcept { return namXuatBan; }
    double getGia() const noexcept { return gia; }
    int getSoLanMuon() const noexcept { return soLanMuon; }

    void setMaTaiLieu(const std::string& ma) { maTaiLieu = ma; }
    void setTenTaiLieu(const std::string& ten) { tenTaiLieu = ten; }
    void setGia(double giaMoi);
    void setSoLanMuon(int n) { soLanMuon = n; }
    void tangLuotMuon() noexcept { ++soLanMuon; }
};
