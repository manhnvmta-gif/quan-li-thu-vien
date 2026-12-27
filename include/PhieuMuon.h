#pragma once
#include <string>
#include "Interfaces.h"

class IChinhSachPhat;

class PhieuMuon : public ILuuTru, public IHienThi {
    std::string maPhieu;
    std::string maDocGia;
    std::string maBanSao;
    std::string maNhanVien;
    std::string ngayMuon;        // dd/mm/yyyy
    std::string hanTra;
    std::string ngayTraThucTe;   // rong khi chua tra
    std::string trangThai{DANG_MUON};
    double phiMuon{0.0};    // thu ngay khi muon, khong tinh vao no phat
public:
    static inline const std::string DANG_MUON = "DangMuon";
    static inline const std::string DA_TRA = "DaTra";
    static inline const std::string MAT_SACH = "MatSach";
    static constexpr double HE_SO_BOI_THUONG = 1.5;   // mat sach: den 150% gia

    PhieuMuon() = default;
    PhieuMuon(std::string maPhieu, std::string maDocGia, std::string maBanSao,
              std::string maNhanVien, std::string ngayMuon, std::string hanTra,
              double phiMuon = 0.0);

    int tinhSoNgayQuaHan() const;                                   // tinh den ngay tra / hom nay
    double tinhTienPhat(const IChinhSachPhat& chinhSach, double giaTaiLieu) const;
    void xacNhanTraSach();
    double xuLyMatSach(const IChinhSachPhat& chinhSach, double giaTaiLieu);
    bool dangMuon() const noexcept { return trangThai == DANG_MUON; }

    void hienThi(std::ostream& os) const override;
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
    static void inTieuDe(std::ostream& os);

    const std::string& getMaPhieu() const noexcept { return maPhieu; }
    const std::string& getMaDocGia() const noexcept { return maDocGia; }
    const std::string& getMaBanSao() const noexcept { return maBanSao; }
    const std::string& getMaNhanVien() const noexcept { return maNhanVien; }
    const std::string& getNgayMuon() const noexcept { return ngayMuon; }
    const std::string& getHanTra() const noexcept { return hanTra; }
    const std::string& getNgayTraThucTe() const noexcept { return ngayTraThucTe; }
    const std::string& getTrangThai() const noexcept { return trangThai; }
    double getPhiMuon() const noexcept { return phiMuon; }
};
