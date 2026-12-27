#pragma once
// ============================================================
//  BanSaoTaiLieu.h - Mot cuon (ban sao vat ly) cua mot tai lieu
// ============================================================
#include <string>
#include "Interfaces.h"

class BanSaoTaiLieu : public ILuuTru, public IHienThi {
    std::string maBanSao;
    std::string maTaiLieu;
    std::string trangThai{SAN_SANG};
    std::string tinhTrang{"Tot"};
    std::string viTriKe;
public:
    // Cac trang thai hop le
    static inline const std::string SAN_SANG = "SanSang";
    static inline const std::string DANG_MUON = "DangMuon";
    static inline const std::string MAT = "Mat";
    static inline const std::string BAO_TRI = "BaoTri";

    BanSaoTaiLieu() = default;
    BanSaoTaiLieu(std::string maBanSao, std::string maTaiLieu, std::string tinhTrang,
                  std::string viTriKe);

    bool coBan() const noexcept { return trangThai != SAN_SANG; }   // dang ban = khong cho muon
    void capNhatTrangThai(const std::string& tt);                     // kiem tra hop le
    void baoMat() { trangThai = MAT; }

    void nhap(std::istream& is);
    void hienThi(std::ostream& os) const override;
    void ghiFile(std::ostream& os) const override;
    void docFile(std::istream& is) override;
    static void inTieuDe(std::ostream& os);

    const std::string& getMaBanSao() const noexcept { return maBanSao; }
    const std::string& getMaTaiLieu() const noexcept { return maTaiLieu; }
    const std::string& getTrangThai() const noexcept { return trangThai; }
    const std::string& getTinhTrang() const noexcept { return tinhTrang; }
    const std::string& getViTriKe() const noexcept { return viTriKe; }
    void setTinhTrang(const std::string& tt) { tinhTrang = tt; }
    void setViTriKe(const std::string& vt) { viTriKe = vt; }
};
