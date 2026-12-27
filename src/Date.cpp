#include "Date.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include "Exceptions.h"

using namespace std;

bool Date::hopLe(int d, int m, int y) noexcept {
    if (y < 1 || m < 1 || m > 12 || d < 1) return false;
    static const int soNgay[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxNgay = soNgay[m - 1];
    bool namNhuan = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    if (m == 2 && namNhuan) maxNgay = 29;
    return d <= maxNgay;
}

Date::Date(int d, int m, int y) : ngay{d}, thang{m}, nam{y} {
    if (!hopLe(d, m, y))
        throw DuLieuKhongHopLeException{"Ngay khong hop le: " + toString()};
}

Date Date::homNay() {
    time_t t = time(nullptr);
    tm* thoiGian = localtime(&t);
    return Date{thoiGian->tm_mday, thoiGian->tm_mon + 1, thoiGian->tm_year + 1900};
}

Date Date::tuChuoi(const string& s) {
    istringstream ss{s};
    Date d;
    if (!(ss >> d)) throw DuLieuKhongHopLeException{"Sai dinh dang ngay (dd/mm/yyyy): " + s};
    return d;
}

string Date::toString() const {
    ostringstream os;
    os << setfill('0') << setw(2) << ngay << '/' << setw(2) << thang << '/'
       << setw(4) << nam;
    return os.str();
}

// Thuat toan doi ngay <-> so ngay tuyet doi (lich Gregory)
long long Date::soNgayTuyetDoi() const noexcept {
    int y = nam - (thang <= 2 ? 1 : 0);
    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;
    int mp = thang > 2 ? thang - 3 : thang + 9;
    long long doy = (153 * mp + 2) / 5 + ngay - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

Date Date::tuSoNgay(long long z) noexcept {
    z += 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    long long doe = z - era * 146097;
    long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long y = yoe + era * 400;
    long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long long mp = (5 * doy + 2) / 153;
    Date kq;
    kq.ngay = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    kq.thang = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    kq.nam = static_cast<int>(y + (kq.thang <= 2 ? 1 : 0));
    return kq;
}

int Date::operator-(const Date& khac) const noexcept {
    return static_cast<int>(soNgayTuyetDoi() - khac.soNgayTuyetDoi());
}
Date Date::operator+(int soNgay) const noexcept { return tuSoNgay(soNgayTuyetDoi() + soNgay); }
bool Date::operator<(const Date& khac) const noexcept { return *this - khac < 0; }
bool Date::operator==(const Date& khac) const noexcept {
    return ngay == khac.ngay && thang == khac.thang && nam == khac.nam;
}

ostream& operator<<(ostream& os, const Date& d) { return os << d.toString(); }

istream& operator>>(istream& is, Date& d) {
    int dd, mm, yy;
    char c1, c2;
    if (is >> dd >> c1 >> mm >> c2 >> yy && c1 == '/' && c2 == '/' && Date::hopLe(dd, mm, yy)) {
        d.ngay = dd;
        d.thang = mm;
        d.nam = yy;
    } else {
        is.setstate(ios::failbit);   // bao loi theo kieu luong chuan (Bai 8.1.14)
    }
    return is;
}
