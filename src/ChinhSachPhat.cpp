#include "ChinhSachPhat.h"
#include <algorithm>
#include <sstream>
#include "Exceptions.h"
#include "TienIch.h"

using namespace std;

double PhatCoDinhTheoNgay::tinhPhat(int soNgayQuaHan, double /*giaTaiLieu*/) const {
    return soNgayQuaHan > 0 ? soNgayQuaHan * mucPhatMoiNgay : 0.0;
}

string PhatCoDinhTheoNgay::ten() const {
    return "Phat co dinh " + tienich::tien(mucPhatMoiNgay) + "/ngay";
}

double PhatTheoPhanTramGia::tinhPhat(int soNgayQuaHan, double giaTaiLieu) const {
    if (soNgayQuaHan <= 0) return 0.0;
    return min(soNgayQuaHan * tiLeMoiNgay * giaTaiLieu, giaTaiLieu);
}

string PhatTheoPhanTramGia::ten() const {
    ostringstream os;   // giu phan le: 0.4 -> "0.4", 2 -> "2"
    os << "Phat " << tiLeMoiNgay * 100 << "% gia/ngay (toi da 100% gia)";
    return os.str();
}

unique_ptr<IChinhSachPhat> taoChinhSachPhat(const string& loai, double thamSo) {
    if (loai == "CoDinh" && thamSo >= 0 && thamSo <= 1e6)
        return make_unique<PhatCoDinhTheoNgay>(thamSo);
    if (loai == "PhanTram" && thamSo >= 0 && thamSo <= 1)
        return make_unique<PhatTheoPhanTramGia>(thamSo);
    throw DuLieuKhongHopLeException{"Chinh sach phat khong hop le: " + loai};
}
