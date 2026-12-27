#pragma once
// ============================================================
//  Date.h - Lop ngay thang (nap chong toan tu - Bai 4)
//  Dinh dang chuoi: dd/mm/yyyy
// ============================================================
#include <iostream>
#include <string>

class Date {
    int ngay{1}, thang{1}, nam{2000};

    long long soNgayTuyetDoi() const noexcept;   // so ngay ke tu 01/01/1970
    static Date tuSoNgay(long long z) noexcept;

public:
    Date() = default;
    Date(int d, int m, int y);                    // nem DuLieuKhongHopLeException neu sai

    static Date homNay();
    static Date tuChuoi(const std::string& s);    // "dd/mm/yyyy"
    static bool hopLe(int d, int m, int y) noexcept;

    int getNgay() const noexcept { return ngay; }
    int getThang() const noexcept { return thang; }
    int getNam() const noexcept { return nam; }
    std::string toString() const;

    int operator-(const Date& khac) const noexcept;   // so ngay chenh lech
    Date operator+(int soNgay) const noexcept;        // cong them so ngay
    bool operator<(const Date& khac) const noexcept;
    bool operator==(const Date& khac) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Date& d);
    friend std::istream& operator>>(std::istream& is, Date& d);
};
