#pragma once
// ============================================================
//  ThuVien.h - Lop dieu phoi trung tam.
//  SO HUU toan bo doi tuong qua unique_ptr (RAII - Bai 3.3):
//  khong co new/delete thu cong, huy ThuVien la giai phong het.
//  Ham tra ve con tro tho (TaiLieu*...) la con tro QUAN SAT,
//  khong so huu - nguoi goi khong duoc delete.
// ============================================================
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "BanSaoTaiLieu.h"
#include "ChinhSachPhat.h"
#include "DocGia.h"
#include "NhanVien.h"
#include "PhieuMuon.h"
#include "TaiLieu.h"

class ThuVien {
    std::vector<std::unique_ptr<TaiLieu>> dsTaiLieu;
    std::vector<std::unique_ptr<BanSaoTaiLieu>> dsBanSaoTaiLieu;
    std::vector<std::unique_ptr<DocGia>> dsDocGia;
    std::vector<std::unique_ptr<NhanVien>> dsNhanVien;
    std::vector<std::unique_ptr<PhieuMuon>> dsPhieuMuon;

    std::unique_ptr<IChinhSachPhat> chinhSachPhat;   // Strategy
    std::string thuMucDuLieu;
    int demPhieu{0};
    std::map<std::string, std::vector<std::string>> dongLoi;   // ten file -> dong khong doc duoc, ghi tra khi luu

    std::string taoMaPhieu();
    void themPhieuTuFile(std::unique_ptr<PhieuMuon> p);
    void docChinhSachPhat();
    PhieuMuon* timPhieuDangMuonCuaBanSao(const std::string& maBanSao) const;

public:
    explicit ThuVien(std::string thuMuc = "data");
    ~ThuVien();
    ThuVien(const ThuVien&) = delete;               // so huu doc quyen -> cam sao chep
    ThuVien& operator=(const ThuVien&) = delete;

    // ---- Tai lieu ----
    void themTaiLieu(std::unique_ptr<TaiLieu> tl);
    void suaTaiLieu(const std::string& ma, std::unique_ptr<TaiLieu> tlMoi);
    void xoaTaiLieu(const std::string& ma);
    TaiLieu* timTheoMa(const std::string& ma) const;
    std::vector<TaiLieu*> timTheoTen(const std::string& tuKhoa) const;
    void sapXepTaiLieu(int tieuChi);   // 1: ten, 2: gia giam dan, 3: luot muon giam dan

    // ---- Ban sao ----
    void themBanSaoTaiLieu(std::unique_ptr<BanSaoTaiLieu> bs);
    BanSaoTaiLieu* timBanSaoTheoMa(const std::string& maBanSao) const;
    int demBanSaoSanSang(const std::string& maTaiLieu) const;

    // ---- Nguoi dung ----
    void themDocGia(std::unique_ptr<DocGia> dg);
    void themNhanVien(std::unique_ptr<NhanVien> nv);
    DocGia* timDocGia(const std::string& ma) const;
    NhanVien* timNhanVien(const std::string& ma) const;

    // ---- Nghiep vu muon / tra ----
    PhieuMuon* muonSach(const std::string& maDocGia, const std::string& maBanSao,
                        const std::string& maNhanVien, int soNgayMuon = 14);
    // Tra ve tien phat; maNhanVien la nguoi nhan sach tra
    double traSach(const std::string& maPhieuMuon, const std::string& maNhanVien);
    double baoMatTaiLieu(const std::string& maBanSao);       // tra ve tien boi thuong
    std::vector<PhieuMuon*> dsPhieuQuaHan() const;

    // ---- Thong ke ----
    void thongKe(std::ostream& os) const;
    double tongGiaTriKho() const;

    // ---- Chinh sach phat (doi Strategy luc chay) ----
    void setChinhSachPhat(std::unique_ptr<IChinhSachPhat> cs);
    const IChinhSachPhat& getChinhSachPhat() const { return *chinhSachPhat; }

    // ---- Luu / doc file ----
    void ghiFile() const;
    bool docFile();   // false: chua co du lieu (thu vien moi); nem LoiFile neu thieu file
    const std::string& getThuMucDuLieu() const noexcept { return thuMucDuLieu; }

    // ---- Truy cap chi doc cho tang giao dien ----
    const std::vector<std::unique_ptr<TaiLieu>>& getDsTaiLieu() const { return dsTaiLieu; }
    const std::vector<std::unique_ptr<BanSaoTaiLieu>>& getDsBanSao() const { return dsBanSaoTaiLieu; }
    const std::vector<std::unique_ptr<DocGia>>& getDsDocGia() const { return dsDocGia; }
    const std::vector<std::unique_ptr<NhanVien>>& getDsNhanVien() const { return dsNhanVien; }
    const std::vector<std::unique_ptr<PhieuMuon>>& getDsPhieuMuon() const { return dsPhieuMuon; }
};
