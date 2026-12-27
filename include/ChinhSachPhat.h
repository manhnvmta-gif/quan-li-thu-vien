#pragma once
// ============================================================
//  ChinhSachPhat.h - MAU STRATEGY (Bai 6.3.16, 10.3)
//  Cach tinh tien phat qua han duoc "cam vao" ThuVien va doi
//  luc chay ma khong sua ThuVien/PhieuMuon -> OCP + DIP.
// ============================================================
#include <memory>
#include <string>

class IChinhSachPhat {
public:
    virtual ~IChinhSachPhat() = default;
    virtual double tinhPhat(int soNgayQuaHan, double giaTaiLieu) const = 0;
    virtual std::string ten() const = 0;
    virtual std::string getLoai() const = 0;        // ten loai va tham so: de luu xuong file
    virtual double getThamSo() const = 0;
};

// Phat mot muc co dinh moi ngay
class PhatCoDinhTheoNgay : public IChinhSachPhat {
    double mucPhatMoiNgay;
public:
    explicit PhatCoDinhTheoNgay(double muc = 5000) : mucPhatMoiNgay{muc} {}
    double tinhPhat(int soNgayQuaHan, double giaTaiLieu) const override;
    std::string ten() const override;
    std::string getLoai() const override { return "CoDinh"; }
    double getThamSo() const override { return mucPhatMoiNgay; }
};

// Phat theo % gia tai lieu moi ngay, toi da bang gia tai lieu
class PhatTheoPhanTramGia : public IChinhSachPhat {
    double tiLeMoiNgay;
public:
    explicit PhatTheoPhanTramGia(double tiLe = 0.02) : tiLeMoiNgay{tiLe} {}
    double tinhPhat(int soNgayQuaHan, double giaTaiLieu) const override;
    std::string ten() const override;
    std::string getLoai() const override { return "PhanTram"; }
    double getThamSo() const override { return tiLeMoiNgay; }
};

// Tao lai chinh sach tu du lieu da luu, nem ngoai le neu loai/tham so sai
std::unique_ptr<IChinhSachPhat> taoChinhSachPhat(const std::string& loai, double thamSo);
