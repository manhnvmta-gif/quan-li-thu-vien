#include "ThuVien.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <numeric>
#include <sstream>
#include "Date.h"
#include "Exceptions.h"
#include "TaiLieuFactory.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

namespace fs = filesystem;

namespace {
const char* FILE_TAI_LIEU = "tailieu.txt";
const char* FILE_BAN_SAO = "bansao.txt";
const char* FILE_DOC_GIA = "docgia.txt";
const char* FILE_NHAN_VIEN = "nhanvien.txt";
const char* FILE_PHIEU_MUON = "phieumuon.txt";
const char* FILE_CHINH_SACH = "chinhsachphat.txt";   // khong bat buoc, thieu -> mac dinh
}  // namespace

ThuVien::ThuVien(string thuMuc)
    : chinhSachPhat{make_unique<PhatCoDinhTheoNgay>(5000)}, thuMucDuLieu{move(thuMuc)} {}

// Huy mac dinh: cac unique_ptr tu giai phong doi tuong (RAII)
ThuVien::~ThuVien() = default;

// ======================= TAI LIEU =======================

void ThuVien::themTaiLieu(unique_ptr<TaiLieu> tl) {
    if (!tl || tl->getMaTaiLieu().empty()) throw DuLieuKhongHopLeException{"Tai lieu thieu ma"};
    if (timTheoMa(tl->getMaTaiLieu())) throw TrungMaException{tl->getMaTaiLieu()};
    dsTaiLieu.push_back(move(tl));   // chuyen quyen so huu vao thu vien
}

void ThuVien::suaTaiLieu(const string& ma, unique_ptr<TaiLieu> tlMoi) {
    auto it = find_if(dsTaiLieu.begin(), dsTaiLieu.end(),
                           [&](const auto& p) { return p->getMaTaiLieu() == ma; });
    if (it == dsTaiLieu.end()) throw KhongTimThayException{"tai lieu", ma};
    tlMoi->setMaTaiLieu(ma);                        // giu nguyen ma
    tlMoi->setSoLanMuon((*it)->getSoLanMuon());     // giu nguyen lich su muon
    *it = move(tlMoi);                         // doi tuong cu tu dong bi huy
}

void ThuVien::xoaTaiLieu(const string& ma) {
    if (!timTheoMa(ma)) throw KhongTimThayException{"tai lieu", ma};
    bool coBanDangMuon = any_of(dsBanSaoTaiLieu.begin(), dsBanSaoTaiLieu.end(),
                                     [&](const auto& bs) {
                                         return bs->getMaTaiLieu() == ma &&
                                                bs->getTrangThai() == BanSaoTaiLieu::DANG_MUON;
                                     });
    if (coBanDangMuon)
        throw ThuVienException{"Khong the xoa: tai lieu " + ma + " con ban sao dang duoc muon"};

    // Xoa tai lieu va moi ban sao cua no (remove_if + erase)
    dsBanSaoTaiLieu.erase(remove_if(dsBanSaoTaiLieu.begin(), dsBanSaoTaiLieu.end(),
                                         [&](const auto& bs) { return bs->getMaTaiLieu() == ma; }),
                          dsBanSaoTaiLieu.end());
    dsTaiLieu.erase(remove_if(dsTaiLieu.begin(), dsTaiLieu.end(),
                                   [&](const auto& p) { return p->getMaTaiLieu() == ma; }),
                    dsTaiLieu.end());
}

TaiLieu* ThuVien::timTheoMa(const string& ma) const {
    return tienich::timTheoMa(dsTaiLieu, ma, [](const TaiLieu& t) { return t.getMaTaiLieu(); });
}

vector<TaiLieu*> ThuVien::timTheoTen(const string& tuKhoa) const {
    vector<TaiLieu*> kq;
    const string khoa = chuThuong(tuKhoa);
    for (const auto& tl : dsTaiLieu)
        if (chuThuong(tl->getTenTaiLieu()).find(khoa) != string::npos ||
            chuThuong(tl->getTacGia()).find(khoa) != string::npos)
            kq.push_back(tl.get());
    return kq;
}

void ThuVien::sapXepTaiLieu(int tieuChi) {
    switch (tieuChi) {
        case 1:
            sort(dsTaiLieu.begin(), dsTaiLieu.end(), [](const auto& a, const auto& b) {
                return a->getTenTaiLieu() < b->getTenTaiLieu();
            });
            break;
        case 2:
            sort(dsTaiLieu.begin(), dsTaiLieu.end(),
                      [](const auto& a, const auto& b) { return a->getGia() > b->getGia(); });
            break;
        case 3:
            sort(dsTaiLieu.begin(), dsTaiLieu.end(), [](const auto& a, const auto& b) {
                return a->getSoLanMuon() > b->getSoLanMuon();
            });
            break;
        default:
            throw DuLieuKhongHopLeException{"Tieu chi sap xep khong hop le"};
    }
}

// ======================= BAN SAO =======================

void ThuVien::themBanSaoTaiLieu(unique_ptr<BanSaoTaiLieu> bs) {
    if (!bs || bs->getMaBanSao().empty()) throw DuLieuKhongHopLeException{"Ban sao thieu ma"};
    if (bs->getMaBanSao().find(',') != string::npos)   // ',' ngan cach danh sach muon cua doc gia
        throw DuLieuKhongHopLeException{"Ma ban sao khong duoc chua ',': " + bs->getMaBanSao()};
    if (timBanSaoTheoMa(bs->getMaBanSao())) throw TrungMaException{bs->getMaBanSao()};
    if (!timTheoMa(bs->getMaTaiLieu())) throw KhongTimThayException{"tai lieu", bs->getMaTaiLieu()};
    dsBanSaoTaiLieu.push_back(move(bs));
}

BanSaoTaiLieu* ThuVien::timBanSaoTheoMa(const string& maBanSao) const {
    return tienich::timTheoMa(dsBanSaoTaiLieu, maBanSao,
                              [](const BanSaoTaiLieu& b) { return b.getMaBanSao(); });
}

int ThuVien::demBanSaoSanSang(const string& maTaiLieu) const {
    return static_cast<int>(count_if(
        dsBanSaoTaiLieu.begin(), dsBanSaoTaiLieu.end(),
        [&](const auto& bs) { return bs->getMaTaiLieu() == maTaiLieu && !bs->coBan(); }));
}

// ======================= NGUOI DUNG =======================

void ThuVien::themDocGia(unique_ptr<DocGia> dg) {
    if (timDocGia(dg->getMa()) || timNhanVien(dg->getMa())) throw TrungMaException{dg->getMa()};
    dsDocGia.push_back(move(dg));
}

void ThuVien::themNhanVien(unique_ptr<NhanVien> nv) {
    if (timDocGia(nv->getMa()) || timNhanVien(nv->getMa())) throw TrungMaException{nv->getMa()};
    dsNhanVien.push_back(move(nv));
}

DocGia* ThuVien::timDocGia(const string& ma) const {
    return tienich::timTheoMa(dsDocGia, ma, [](const DocGia& d) { return d.getMa(); });
}

NhanVien* ThuVien::timNhanVien(const string& ma) const {
    return tienich::timTheoMa(dsNhanVien, ma, [](const NhanVien& n) { return n.getMa(); });
}

// ======================= MUON / TRA =======================

string ThuVien::taoMaPhieu() {
    ostringstream os;
    os << "PM" << setw(4) << setfill('0') << ++demPhieu;
    return os.str();
}

PhieuMuon* ThuVien::timPhieuDangMuonCuaBanSao(const string& maBanSao) const {
    auto it = find_if(dsPhieuMuon.begin(), dsPhieuMuon.end(), [&](const auto& p) {
        return p->getMaBanSao() == maBanSao && p->dangMuon();
    });
    return it == dsPhieuMuon.end() ? nullptr : it->get();
}

PhieuMuon* ThuVien::muonSach(const string& maDocGia, const string& maBanSao,
                             const string& maNhanVien, int soNgayMuon) {
    DocGia* dg = timDocGia(maDocGia);
    if (!dg) throw KhongTimThayException{"doc gia", maDocGia};
    NhanVien* nv = timNhanVien(maNhanVien);
    if (!nv) throw KhongTimThayException{"nhan vien", maNhanVien};
    BanSaoTaiLieu* bs = timBanSaoTheoMa(maBanSao);
    if (!bs) throw KhongTimThayException{"ban sao", maBanSao};
    if (bs->coBan()) throw BanSaoKhongSanSangException{maBanSao, bs->getTrangThai()};
    TaiLieu* tl = timTheoMa(bs->getMaTaiLieu());
    if (!tl) throw KhongTimThayException{"tai lieu", bs->getMaTaiLieu()};
    if (soNgayMuon < 1 || soNgayMuon > 60)
        throw DuLieuKhongHopLeException{"So ngay muon phai tu 1 den 60"};

    // Kiem tra truoc het, roi moi thay doi trang thai -> neu loi thi du lieu khong bi nua voi
    dg->themSachMuon(maBanSao);   // co the nem VuotGioiHanMuon / DocGiaNoPhat

    Date homNay = Date::homNay();
    auto phieu = make_unique<PhieuMuon>(taoMaPhieu(), maDocGia, maBanSao, maNhanVien,
                                             homNay.toString(), (homNay + soNgayMuon).toString(),
                                             tl->tinhPhiMuon(soNgayMuon));
    bs->capNhatTrangThai(BanSaoTaiLieu::DANG_MUON);
    tl->tangLuotMuon();
    nv->xuLyMuonTra();

    PhieuMuon* kq = phieu.get();
    dsPhieuMuon.push_back(move(phieu));
    return kq;
}

double ThuVien::traSach(const string& maPhieuMuon, const string& maNhanVien) {
    PhieuMuon* phieu = tienich::timTheoMa(dsPhieuMuon, maPhieuMuon,
                                          [](const PhieuMuon& p) { return p.getMaPhieu(); });
    if (!phieu) throw KhongTimThayException{"phieu muon", maPhieuMuon};
    NhanVien* nv = timNhanVien(maNhanVien);
    if (!nv) throw KhongTimThayException{"nhan vien", maNhanVien};
    BanSaoTaiLieu* bs = timBanSaoTheoMa(phieu->getMaBanSao());
    TaiLieu* tl = bs ? timTheoMa(bs->getMaTaiLieu()) : nullptr;
    double gia = tl ? tl->getGia() : 0.0;

    phieu->xacNhanTraSach();   // nem ngoai le neu phieu da tra
    double tienPhat = phieu->tinhTienPhat(*chinhSachPhat, gia);

    if (bs) bs->capNhatTrangThai(BanSaoTaiLieu::SAN_SANG);
    if (DocGia* dg = timDocGia(phieu->getMaDocGia())) {
        dg->xoaSachMuon(phieu->getMaBanSao());
        if (tienPhat > 0) dg->themNoPhat(tienPhat);
    }
    nv->xuLyMuonTra();
    return tienPhat;
}

double ThuVien::baoMatTaiLieu(const string& maBanSao) {
    BanSaoTaiLieu* bs = timBanSaoTheoMa(maBanSao);
    if (!bs) throw KhongTimThayException{"ban sao", maBanSao};
    PhieuMuon* phieu = timPhieuDangMuonCuaBanSao(maBanSao);
    if (!phieu) throw ThuVienException{"Ban sao " + maBanSao + " khong co phieu muon nao dang mo"};
    TaiLieu* tl = timTheoMa(bs->getMaTaiLieu());
    double gia = tl ? tl->getGia() : 0.0;

    double boiThuong = phieu->xuLyMatSach(*chinhSachPhat, gia);
    bs->baoMat();
    if (DocGia* dg = timDocGia(phieu->getMaDocGia())) {
        dg->xoaSachMuon(maBanSao);
        dg->themNoPhat(boiThuong);
    }
    return boiThuong;
}

vector<PhieuMuon*> ThuVien::dsPhieuQuaHan() const {
    vector<PhieuMuon*> kq;
    for (const auto& p : dsPhieuMuon)
        if (p->dangMuon() && p->tinhSoNgayQuaHan() > 0) kq.push_back(p.get());
    return kq;
}

// ======================= THONG KE =======================

double ThuVien::tongGiaTriKho() const {
    // accumulate + lambda (Bai 9.3.10): cong gia cua moi ban sao chua bi mat
    return accumulate(dsBanSaoTaiLieu.begin(), dsBanSaoTaiLieu.end(), 0.0,
                           [this](double tong, const auto& bs) {
                               if (bs->getTrangThai() == BanSaoTaiLieu::MAT) return tong;
                               const TaiLieu* tl = timTheoMa(bs->getMaTaiLieu());
                               return tong + (tl ? tl->getGia() : 0.0);
                           });
}

void ThuVien::thongKe(ostream& os) const {
    os << "================ THONG KE THU VIEN ================\n";
    os << "So dau tai lieu : " << dsTaiLieu.size() << '\n'
       << "So ban sao      : " << dsBanSaoTaiLieu.size() << '\n'
       << "So doc gia      : " << dsDocGia.size() << '\n'
       << "So nhan vien    : " << dsNhanVien.size() << '\n'
       << "So phieu muon   : " << dsPhieuMuon.size() << "\n\n";

    map<string, int> theoLoai;
    for (const auto& tl : dsTaiLieu) ++theoLoai[tl->getLoai()];
    os << "Tai lieu theo loai:\n";
    for (const auto& [loai, so] : theoLoai) os << "  - " << left << setw(20) << loai << so << '\n';

    map<string, int> theoTrangThai;
    for (const auto& bs : dsBanSaoTaiLieu) ++theoTrangThai[bs->getTrangThai()];
    os << "Ban sao theo trang thai:\n";
    for (const auto& [tt, so] : theoTrangThai) os << "  - " << left << setw(20) << tt << so << '\n';

    // Top 3 muon nhieu nhat: sao chep con tro quan sat roi sap xep (khong dong vao ds goc)
    vector<const TaiLieu*> top;
    for (const auto& tl : dsTaiLieu) top.push_back(tl.get());
    sort(top.begin(), top.end(),
              [](const TaiLieu* a, const TaiLieu* b) { return a->getSoLanMuon() > b->getSoLanMuon(); });
    os << "Top 3 tai lieu duoc muon nhieu nhat:\n";
    for (size_t i = 0; i < top.size() && i < 3; ++i)
        os << "  " << i + 1 << ". " << top[i]->getTenTaiLieu() << " (" << top[i]->getSoLanMuon()
           << " luot)\n";

    auto soDangMuon = count_if(dsPhieuMuon.begin(), dsPhieuMuon.end(),
                                    [](const auto& p) { return p->dangMuon(); });
    double tongNo = accumulate(dsDocGia.begin(), dsDocGia.end(), 0.0,
                                    [](double t, const auto& dg) { return t + dg->getTienPhatNo(); });
    double tongPhi = accumulate(dsPhieuMuon.begin(), dsPhieuMuon.end(), 0.0,
                                [](double t, const auto& p) { return t + p->getPhiMuon(); });
    os << "\nPhieu dang muon : " << soDangMuon << '\n'
       << "Phieu qua han   : " << dsPhieuQuaHan().size() << '\n'
       << "Tong phi muon   : " << tien(tongPhi) << '\n'
       << "Tong no phat    : " << tien(tongNo) << '\n'
       << "Tong gia tri kho: " << tien(tongGiaTriKho()) << '\n'
       << "Chinh sach phat : " << chinhSachPhat->ten() << '\n'
       << "===================================================\n";
}

void ThuVien::setChinhSachPhat(unique_ptr<IChinhSachPhat> cs) {
    if (!cs) throw DuLieuKhongHopLeException{"Chinh sach phat rong"};
    chinhSachPhat = move(cs);
}

// ======================= FILE =======================

// Ghi tat ca ra file .tmp truoc, thanh cong het moi thay file that
// -> day dia / mat dien giua chung khong lam hong du lieu cu.
void ThuVien::ghiFile() const {
    vector<pair<fs::path, fs::path>> choThay;   // {file tam, file that}
    auto ghiTam = [&](const char* ten, const auto& ghi) {
        const fs::path dich = fs::path{thuMucDuLieu} / ten;
        fs::path tam = dich;
        tam += ".tmp";
        ofstream f{tam};
        if (!f) throw LoiFileException{tam.string()};
        ghi(f);
        if (auto it = dongLoi.find(ten); it != dongLoi.end())
            for (const auto& dong : it->second) f << dong << '\n';
        f.close();   // dong truoc roi moi kiem tra: loi ghi co the chi lo ra khi xa bo dem
        if (!f) throw LoiFileException{tam.string(), "Ghi file that bai"};
        choThay.emplace_back(tam, dich);
    };

    ghiTam(FILE_TAI_LIEU, [&](ostream& f) {
        for (const auto& tl : dsTaiLieu) {   // da hinh: ghi kem ten loai de doc lai bang Factory
            f << tl->getLoai() << '|';
            tl->ghiFile(f);
            f << '\n';
        }
    });
    ghiTam(FILE_BAN_SAO, [&](ostream& f) { ghiDanhSach(f, dsBanSaoTaiLieu); });
    ghiTam(FILE_DOC_GIA, [&](ostream& f) { ghiDanhSach(f, dsDocGia); });
    ghiTam(FILE_NHAN_VIEN, [&](ostream& f) { ghiDanhSach(f, dsNhanVien); });
    ghiTam(FILE_PHIEU_MUON, [&](ostream& f) { ghiDanhSach(f, dsPhieuMuon); });
    ghiTam(FILE_CHINH_SACH, [&](ostream& f) {
        f << chinhSachPhat->getLoai() << '|' << setprecision(15) << chinhSachPhat->getThamSo() << '\n';
    });

    for (const auto& [tam, dich] : choThay) {
        error_code loi;
        fs::rename(tam, dich, loi);   // ghi de file cu
        if (loi) throw LoiFileException{dich.string(), "Khong ghi de duoc file"};
    }
}

// Phieu da dong co the tro toi tai lieu da xoa (lich su), nen chi kiem tra
// tham chieu voi phieu dang muon.
void ThuVien::themPhieuTuFile(unique_ptr<PhieuMuon> p) {
    const string& ma = p->getMaPhieu();
    if (ma.empty()) throw DuLieuKhongHopLeException{"Thieu ma phieu"};
    if (tienich::timTheoMa(dsPhieuMuon, ma, [](const PhieuMuon& x) { return x.getMaPhieu(); }))
        throw TrungMaException{ma};
    if (p->dangMuon()) {
        if (!timDocGia(p->getMaDocGia())) throw KhongTimThayException{"doc gia", p->getMaDocGia()};
        if (!timBanSaoTheoMa(p->getMaBanSao()))
            throw KhongTimThayException{"ban sao", p->getMaBanSao()};
        if (timPhieuDangMuonCuaBanSao(p->getMaBanSao()))
            throw DuLieuKhongHopLeException{"Ban sao " + p->getMaBanSao() + " da co phieu dang muon"};
    }
    dsPhieuMuon.push_back(move(p));
}

void ThuVien::docChinhSachPhat() {
    ifstream f{fs::path{thuMucDuLieu} / FILE_CHINH_SACH};
    if (!f) return;   // du lieu cu chua co file nay: giu chinh sach mac dinh
    try {
        string loai = docTruong(f);
        chinhSachPhat = taoChinhSachPhat(loai, docSoThuc(f));
    } catch (const ThuVienException& e) {
        cerr << "  [Canh bao] " << FILE_CHINH_SACH << ": " << e.what() << " -> dung "
             << chinhSachPhat->ten() << '\n';
    }
}

bool ThuVien::docFile() {
    // Thieu het -> thu vien moi. Chi thieu mot phan -> bao loi, vi neu chay tiep
    // roi luu thi se ghi de mat cac file con lai.
    string thieu;
    int soThieu = 0;
    const auto batBuoc = {FILE_TAI_LIEU, FILE_BAN_SAO, FILE_DOC_GIA, FILE_NHAN_VIEN, FILE_PHIEU_MUON};
    for (const char* ten : batBuoc)
        if (!fs::exists(fs::path{thuMucDuLieu} / ten)) {
            thieu += (soThieu++ ? ", " : "") + string{ten};
        }
    if (soThieu == static_cast<int>(batBuoc.size())) return false;
    if (soThieu > 0)
        throw LoiFileException{thieu, "Thu muc '" + thuMucDuLieu + "' thieu file du lieu"};

    dsTaiLieu.clear();
    dsBanSaoTaiLieu.clear();
    dsDocGia.clear();
    dsNhanVien.clear();
    dsPhieuMuon.clear();
    dongLoi.clear();

    auto moDoc = [this](const char* ten) {
        const fs::path duongDan = fs::path{thuMucDuLieu} / ten;
        ifstream f{duongDan};
        if (!f) throw LoiFileException{duongDan.string()};
        return f;
    };

    // Tai lieu la lop da hinh -> dung Factory tao dung lop con theo truong dau dong
    {
        auto f = moDoc(FILE_TAI_LIEU);
        string dong;
        int soDong = 0;
        while (getline(f, dong)) {
            ++soDong;
            if (trim(dong).empty()) continue;
            try {
                istringstream ss{dong};
                auto tl = TaiLieuFactory::tao(docTruong(ss));
                tl->docFile(ss);
                themTaiLieu(move(tl));
            } catch (const exception& e) {
                dongLoi[FILE_TAI_LIEU].push_back(dong);
                cerr << "  [Canh bao] " << FILE_TAI_LIEU << " dong " << soDong
                     << " bi bo qua: " << e.what() << '\n';
            }
        }
    }

    // Thu tu quan trong: doi tuong duoc tham chieu phai doc truoc.
    // Dung lai cac ham them...() de kiem tra trung ma va tham chieu.
    auto fBanSao = moDoc(FILE_BAN_SAO);
    docDanhSach<BanSaoTaiLieu>(fBanSao, FILE_BAN_SAO, dongLoi[FILE_BAN_SAO],
                               [this](auto p) { themBanSaoTaiLieu(move(p)); });
    auto fDocGia = moDoc(FILE_DOC_GIA);
    docDanhSach<DocGia>(fDocGia, FILE_DOC_GIA, dongLoi[FILE_DOC_GIA],
                        [this](auto p) { themDocGia(move(p)); });
    auto fNhanVien = moDoc(FILE_NHAN_VIEN);
    docDanhSach<NhanVien>(fNhanVien, FILE_NHAN_VIEN, dongLoi[FILE_NHAN_VIEN],
                          [this](auto p) { themNhanVien(move(p)); });
    auto fPhieu = moDoc(FILE_PHIEU_MUON);
    docDanhSach<PhieuMuon>(fPhieu, FILE_PHIEU_MUON, dongLoi[FILE_PHIEU_MUON],
                           [this](auto p) { themPhieuTuFile(move(p)); });
    docChinhSachPhat();

    // Tiep tuc danh so phieu tu so lon nhat da co, ke ca phieu nam trong dong loi
    demPhieu = 0;
    auto capNhatDem = [this](const string& ma) {
        try {
            demPhieu = max(demPhieu, stoi(ma.substr(2)));
        } catch (const logic_error&) { /* ma phieu khong theo mau PMxxxx: bo qua */ }
    };
    for (const auto& p : dsPhieuMuon) capNhatDem(p->getMaPhieu());
    for (const auto& dong : dongLoi[FILE_PHIEU_MUON]) {
        istringstream ss{dong};
        capNhatDem(docTruong(ss));
    }
    return true;
}
