#pragma once
// ============================================================
//  Menu.h - Tang giao dien console (tach rieng khoi nghiep vu - SRP)
// ============================================================
#include <functional>
#include <string>
#include "ThuVien.h"

class Menu {
    ThuVien& thuVien;
    bool daThayDoi{false};   // co du lieu chua luu?

    // Chay mot thao tac, bat va bao loi tap trung (Bai 7)
    void thucHien(const std::function<void()>& thaoTac);

    void menuTaiLieu();
    void menuBanSao();
    void menuNguoiDung();
    void menuMuonTra();
    void menuChinhSachPhat();

    void themTaiLieu();
    void suaTaiLieu();
    void xoaTaiLieu();
    void timTaiLieu();
    void hienThiTaiLieu() const;
    void sapXepTaiLieu();

    void themBanSao();
    void hienThiBanSao() const;
    void capNhatBanSao();

    void themDocGia();
    void themNhanVien();
    void hienThiNguoiDung() const;
    void dongTienPhat();
    void kiemKeKho() const;

    void muonSach();
    void traSach();
    void baoMat();
    void hienThiPhieu(bool chiQuaHan) const;

    bool luu();   // false neu luu that bai

public:
    explicit Menu(ThuVien& tv) : thuVien{tv} {}
    void chay();
};
