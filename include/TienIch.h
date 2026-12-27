#pragma once
// ============================================================
//  TienIch.h - Ham tien ich: nhap lieu an toan, xu ly chuoi,
//  va cac function template dung chung (Bai 8, Bai 9)
// ============================================================
#include <algorithm>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace tienich {

// ---- Xu ly chuoi ----
std::string trim(const std::string& s);
std::string chuThuong(std::string s);
std::vector<std::string> tach(const std::string& s, char kyTu);
std::string noi(const std::vector<std::string>& ds, char kyTu);
std::string catNgan(const std::string& s, size_t doDai);
std::string tien(double soTien);               // 85000 -> "85.000d"
double lamTronTien(double soTien);        // tien VND khong co phan le

// ---- Nhap lieu an toan tu ban phim (luon dung getline, tranh loi >> roi getline) ----
std::string nhapChuoi(std::istream& is, const std::string& loiNhac, bool choPhepRong = false);
std::string nhapMa(std::istream& is, const std::string& loiNhac);   // chi chu, so, '-', '_'
int nhapSoNguyen(std::istream& is, const std::string& loiNhac, int min, int max);
double nhapSoThuc(std::istream& is, const std::string& loiNhac, double min, double max);
bool xacNhan(std::istream& is, const std::string& loiNhac);   // y/n

// ---- Doc mot truong trong dong du lieu file, phan cach boi '|' ----
std::string docTruong(std::istream& is);
int docSoNguyen(std::istream& is);
double docSoThuc(std::istream& is);

// ============================================================
//  FUNCTION TEMPLATES (Bai 9.1)
// ============================================================

// Tim phan tu theo ma trong vector<unique_ptr<T>>. Tra ve con tro
// KHONG SO HUU (chi de quan sat), nullptr neu khong thay.
template <typename T, typename LayMa>
T* timTheoMa(const std::vector<std::unique_ptr<T>>& ds, const std::string& ma, LayMa layMa) {
    auto it = std::find_if(ds.begin(), ds.end(),
                           [&](const std::unique_ptr<T>& p) { return layMa(*p) == ma; });
    return it == ds.end() ? nullptr : it->get();
}

// Ghi ca danh sach: moi doi tuong mot dong
template <typename T>
void ghiDanhSach(std::ostream& os, const std::vector<std::unique_ptr<T>>& ds) {
    for (const auto& p : ds) {
        p->ghiFile(os);
        os << '\n';
    }
}

// Doc ca danh sach cho cac lop KHONG da hinh (tao bang make_unique<T>).
// "them" nhan quyen so huu doi tuong va kiem tra trung ma / tham chieu.
// Dong loi -> canh bao va giu nguyen van trong dongLoi de ghi tra lai khi luu.
template <typename T, typename Them>
void docDanhSach(std::istream& is, const std::string& tenFile, std::vector<std::string>& dongLoi, Them them) {
    std::string dong;
    int soDong = 0;
    while (std::getline(is, dong)) {
        ++soDong;
        if (trim(dong).empty()) continue;
        try {
            std::istringstream ss{dong};
            auto p = std::make_unique<T>();
            p->docFile(ss);
            them(std::move(p));
        } catch (const std::exception& e) {
            dongLoi.push_back(dong);
            std::cerr << "  [Canh bao] " << tenFile << " dong " << soDong
                      << " bi bo qua: " << e.what() << '\n';
        }
    }
}

}  // namespace tienich
