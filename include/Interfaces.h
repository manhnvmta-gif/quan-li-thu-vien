#pragma once
// ============================================================
//  Interfaces.h - Cac giao dien (interface) dung chung (Bai 6.3)
//  Mot lop co the hien thuc NHIEU interface -> da ke thua (Bai 5.2)
// ============================================================
#include <iostream>

// Doi tuong co the luu xuong / doc len tu luong (file, chuoi)
class ILuuTru {
public:
    virtual ~ILuuTru() = default;
    virtual void ghiFile(std::ostream& os) const = 0;
    virtual void docFile(std::istream& is) = 0;
};

// Doi tuong co the hien thi ra luong
class IHienThi {
public:
    virtual ~IHienThi() = default;
    virtual void hienThi(std::ostream& os) const = 0;
};

// Mot operator<< duy nhat dung cho MOI lop hien thuc IHienThi (Bai 4 + da hinh)
inline std::ostream& operator<<(std::ostream& os, const IHienThi& doiTuong) {
    doiTuong.hienThi(os);
    return os;
}
