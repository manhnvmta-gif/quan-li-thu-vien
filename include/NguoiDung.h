#pragma once
// ============================================================
//  NguoiDung.h - Lop TRUU TUONG cho DocGia va NhanVien
// ============================================================
#include <string>
#include "Interfaces.h"

class NguoiDung : public ILuuTru, public IHienThi {
protected:
    std::string ma;
    std::string hoTen;
    std::string sdt;

    void hienThiChung(std::ostream& os) const;
public:
    NguoiDung() = default;
    NguoiDung(std::string ma, std::string hoTen, std::string sdt);
    virtual ~NguoiDung() = default;

    void hienThi(std::ostream& os) const override = 0;
    virtual std::string getVaiTro() const = 0;
    virtual void nhap(std::istream& is);
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;

    const std::string& getMa() const noexcept { return ma; }
    const std::string& getHoTen() const noexcept { return hoTen; }
    const std::string& getSdt() const noexcept { return sdt; }
    void setHoTen(const std::string& ten) { hoTen = ten; }
    void setSdt(const std::string& s);
};
