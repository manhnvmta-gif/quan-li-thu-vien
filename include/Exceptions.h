#pragma once
// ============================================================
//  Exceptions.h - Cay ngoai le rieng cua he thong (Bai 7)
//  Tat ca ke thua runtime_error -> co san what().
// ============================================================
#include <stdexcept>
#include <string>

// Lop goc cho moi loi nghiep vu cua thu vien
class ThuVienException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class KhongTimThayException : public ThuVienException {
public:
    KhongTimThayException(const std::string& doiTuong, const std::string& ma)
        : ThuVienException{"Khong tim thay " + doiTuong + " co ma: " + ma} {}
};

class TrungMaException : public ThuVienException {
public:
    explicit TrungMaException(const std::string& ma)
        : ThuVienException{"Ma da ton tai: " + ma} {}
};

// Ngoai le mang du lieu phu (Bai 7.2.6)
class VuotGioiHanMuonException : public ThuVienException {
    int soDangMuon;
    int gioiHan;
public:
    VuotGioiHanMuonException(const std::string& maDocGia, int dangMuon, int max)
        : ThuVienException{"Doc gia " + maDocGia + " da muon " + std::to_string(dangMuon) +
                           "/" + std::to_string(max) + " cuon, khong the muon them"},
          soDangMuon{dangMuon}, gioiHan{max} {}
    int getSoDangMuon() const noexcept { return soDangMuon; }
    int getGioiHan() const noexcept { return gioiHan; }
};

class DocGiaNoPhatException : public ThuVienException {
public:
    DocGiaNoPhatException(const std::string& maDocGia, double soTien)
        : ThuVienException{"Doc gia " + maDocGia + " dang no phat " +
                           std::to_string(static_cast<long long>(soTien)) +
                           "d, can thanh toan truoc khi muon"} {}
};

class BanSaoKhongSanSangException : public ThuVienException {
public:
    BanSaoKhongSanSangException(const std::string& maBanSao, const std::string& trangThai)
        : ThuVienException{"Ban sao " + maBanSao + " khong san sang (trang thai: " + trangThai + ")"} {}
};

class DuLieuKhongHopLeException : public ThuVienException {
public:
    using ThuVienException::ThuVienException;
};

class LoiFileException : public ThuVienException {
public:
    explicit LoiFileException(const std::string& tenFile, const std::string& moTa = "Khong mo duoc file")
        : ThuVienException{moTa + ": " + tenFile} {}
};

// Khong phai loi nghiep vu: bao hieu dau vao (ban phim/file) da het -> thoat chuong trinh
class KetThucNhapException : public std::runtime_error {
public:
    KetThucNhapException() : std::runtime_error{"Ket thuc dau vao"} {}
};
