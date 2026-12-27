#include "Menu.h"
#include <iostream>
#include "Exceptions.h"
#include "TaiLieuFactory.h"
#include "TienIch.h"

using namespace std;

using namespace tienich;

namespace {
void tieuDe(const string& s) { cout << "\n========== " << s << " ==========\n"; }
}  // namespace

// Moi thao tac chay trong try/catch: loi nghiep vu chi bao ra man hinh,
// chuong trinh van tiep tuc (Bai 7). Thu tu catch: cu the -> tong quat.
void Menu::thucHien(const function<void()>& thaoTac) {
    try {
        thaoTac();
    } catch (const KetThucNhapException&) {
        throw;                                       // nem lai: de vong lap chinh thoat
    } catch (const VuotGioiHanMuonException& e) {
        cerr << "[Loi] " << e.what() << " (gioi han " << e.getGioiHan() << " cuon)\n";
    } catch (const ThuVienException& e) {
        cerr << "[Loi] " << e.what() << '\n';
    } catch (const exception& e) {
        cerr << "[Loi he thong] " << e.what() << '\n';
    }
}

void Menu::chay() {
    while (true) {
        tieuDe("QUAN LY THU VIEN");
        cout << " 1. Quan ly tai lieu\n"
                " 2. Quan ly ban sao\n"
                " 3. Quan ly doc gia & nhan vien\n"
                " 4. Muon / tra sach\n"
                " 5. Thong ke\n"
                " 6. Doi chinh sach phat (Strategy)\n"
                " 7. Luu du lieu\n"
                " 0. Thoat\n";
        int chon;
        try {
            chon = nhapSoNguyen(cin, "Chon: ", 0, 7);
        } catch (const KetThucNhapException&) {
            chon = 0;
        }
        try {
            switch (chon) {
                case 1: menuTaiLieu(); break;
                case 2: menuBanSao(); break;
                case 3: menuNguoiDung(); break;
                case 4: menuMuonTra(); break;
                case 5: thucHien([this] { thuVien.thongKe(cout); }); break;
                case 6: menuChinhSachPhat(); break;
                case 7: luu(); break;
                case 0:
                    if (daThayDoi && cin && xacNhan(cin, "Du lieu da thay doi. Luu truoc khi thoat?") &&
                        !luu()) {
                        cout << "Chua luu duoc nen chua thoat. Muon bo thay doi: chon 0 roi tra loi n.\n";
                        break;   // ra khoi switch, quay lai menu chinh
                    }
                    cout << "Tam biet!\n";
                    return;
            }
        } catch (const KetThucNhapException&) {
            cout << "\nHet dau vao, thoat chuong trinh.\n";
            return;
        }
    }
}

// ======================= TAI LIEU =======================

void Menu::menuTaiLieu() {
    while (true) {
        tieuDe("TAI LIEU");
        cout << " 1. Them tai lieu\n 2. Sua tai lieu\n 3. Xoa tai lieu\n 4. Tim kiem\n"
                " 5. Hien thi tat ca\n 6. Sap xep\n 0. Quay lai\n";
        switch (nhapSoNguyen(cin, "Chon: ", 0, 6)) {
            case 1: thucHien([this] { themTaiLieu(); }); break;
            case 2: thucHien([this] { suaTaiLieu(); }); break;
            case 3: thucHien([this] { xoaTaiLieu(); }); break;
            case 4: thucHien([this] { timTaiLieu(); }); break;
            case 5: hienThiTaiLieu(); break;
            case 6: thucHien([this] { sapXepTaiLieu(); }); break;
            case 0: return;
        }
    }
}

namespace {
// Cho nguoi dung chon loai roi goi Factory tao doi tuong
unique_ptr<TaiLieu> chonLoaiVaTao() {
    auto loai = TaiLieuFactory::cacLoai();
    for (size_t i = 0; i < loai.size(); ++i) cout << "  " << i + 1 << ". " << loai[i] << '\n';
    int k = nhapSoNguyen(cin, "  Loai tai lieu: ", 1, static_cast<int>(loai.size()));
    return TaiLieuFactory::tao(loai[k - 1]);
}
}  // namespace

void Menu::themTaiLieu() {
    auto tl = chonLoaiVaTao();
    string ma = nhapMa(cin, "  Ma tai lieu: ");
    if (thuVien.timTheoMa(ma)) throw TrungMaException{ma};   // bao trung ma ngay, khoi nhap het
    tl->setMaTaiLieu(ma);
    tl->nhap(cin);                       // da hinh: goi dung nhap() cua lop con
    thuVien.themTaiLieu(move(tl));
    daThayDoi = true;
    cout << "=> Da them tai lieu.\n";
}

void Menu::suaTaiLieu() {
    string ma = nhapChuoi(cin, "Ma tai lieu can sua: ");
    TaiLieu* cu = thuVien.timTheoMa(ma);
    if (!cu) throw KhongTimThayException{"tai lieu", ma};
    cout << "Thong tin hien tai:\n" << *cu << "Nhap thong tin moi:\n";
    auto moi = chonLoaiVaTao();
    moi->setMaTaiLieu(ma);
    cout << "  (Ma tai lieu giu nguyen: " << ma << ")\n";
    moi->nhap(cin);
    thuVien.suaTaiLieu(ma, move(moi));
    daThayDoi = true;
    cout << "=> Da cap nhat.\n";
}

void Menu::xoaTaiLieu() {
    string ma = nhapChuoi(cin, "Ma tai lieu can xoa: ");
    if (!thuVien.timTheoMa(ma)) throw KhongTimThayException{"tai lieu", ma};
    if (!xacNhan(cin, "Xoa tai lieu " + ma + " va toan bo ban sao cua no?")) return;
    thuVien.xoaTaiLieu(ma);
    daThayDoi = true;
    cout << "=> Da xoa.\n";
}

void Menu::timTaiLieu() {
    cout << "  1. Theo ma\n  2. Theo ten / tac gia\n";
    if (nhapSoNguyen(cin, "  Chon: ", 1, 2) == 1) {
        string ma = nhapChuoi(cin, "  Ma: ");
        TaiLieu* tl = thuVien.timTheoMa(ma);
        if (!tl) throw KhongTimThayException{"tai lieu", ma};
        TaiLieu::inTieuDe(cout);
        cout << *tl;
        cout << "  So ban sao san sang: " << thuVien.demBanSaoSanSang(ma)
             << " | Phi muon 14 ngay: " << tien(tl->tinhPhiMuon(14)) << '\n';
    } else {
        auto kq = thuVien.timTheoTen(nhapChuoi(cin, "  Tu khoa: "));
        if (kq.empty()) {
            cout << "  Khong co ket qua.\n";
            return;
        }
        TaiLieu::inTieuDe(cout);
        for (const TaiLieu* tl : kq) cout << *tl;
    }
}

void Menu::hienThiTaiLieu() const {
    const auto& ds = thuVien.getDsTaiLieu();
    if (ds.empty()) {
        cout << "  (Chua co tai lieu)\n";
        return;
    }
    TaiLieu::inTieuDe(cout);
    for (const auto& tl : ds) cout << *tl;   // operator<< + hienThi() ao
}

void Menu::sapXepTaiLieu() {
    cout << "  1. Theo ten (A-Z)\n  2. Theo gia (giam dan)\n  3. Theo luot muon (giam dan)\n";
    thuVien.sapXepTaiLieu(nhapSoNguyen(cin, "  Chon: ", 1, 3));
    hienThiTaiLieu();
}

// ======================= BAN SAO =======================

void Menu::menuBanSao() {
    while (true) {
        tieuDe("BAN SAO");
        cout << " 1. Them ban sao\n 2. Hien thi tat ca\n 3. Cap nhat trang thai / tinh trang\n"
                " 0. Quay lai\n";
        switch (nhapSoNguyen(cin, "Chon: ", 0, 3)) {
            case 1: thucHien([this] { themBanSao(); }); break;
            case 2: hienThiBanSao(); break;
            case 3: thucHien([this] { capNhatBanSao(); }); break;
            case 0: return;
        }
    }
}

void Menu::themBanSao() {
    auto bs = make_unique<BanSaoTaiLieu>();
    bs->nhap(cin);
    thuVien.themBanSaoTaiLieu(move(bs));
    daThayDoi = true;
    cout << "=> Da them ban sao.\n";
}

void Menu::hienThiBanSao() const {
    BanSaoTaiLieu::inTieuDe(cout);
    for (const auto& bs : thuVien.getDsBanSao()) cout << *bs;
}

void Menu::capNhatBanSao() {
    string ma = nhapChuoi(cin, "Ma ban sao: ");
    BanSaoTaiLieu* bs = thuVien.timBanSaoTheoMa(ma);
    if (!bs) throw KhongTimThayException{"ban sao", ma};
    if (bs->getTrangThai() == BanSaoTaiLieu::DANG_MUON)
        throw ThuVienException{"Ban sao dang duoc muon, hay xu ly qua chuc nang muon/tra"};
    cout << "  Trang thai moi: 1. SanSang  2. BaoTri\n";
    int k = nhapSoNguyen(cin, "  Chon: ", 1, 2);
    bs->capNhatTrangThai(k == 1 ? BanSaoTaiLieu::SAN_SANG : BanSaoTaiLieu::BAO_TRI);
    bs->setTinhTrang(nhapChuoi(cin, "  Tinh trang (Tot/Kha/Cu/Hong): "));
    daThayDoi = true;
    cout << "=> Da cap nhat.\n";
}

// ======================= NGUOI DUNG =======================

void Menu::menuNguoiDung() {
    while (true) {
        tieuDe("DOC GIA & NHAN VIEN");
        cout << " 1. Them doc gia\n 2. Them nhan vien\n 3. Hien thi tat ca\n"
                " 4. Doc gia dong tien phat\n 5. Nhan vien kiem ke kho\n 0. Quay lai\n";
        switch (nhapSoNguyen(cin, "Chon: ", 0, 5)) {
            case 1: thucHien([this] { themDocGia(); }); break;
            case 2: thucHien([this] { themNhanVien(); }); break;
            case 3: hienThiNguoiDung(); break;
            case 4: thucHien([this] { dongTienPhat(); }); break;
            case 5: thucHien([this] { kiemKeKho(); }); break;
            case 0: return;
        }
    }
}

void Menu::themDocGia() {
    auto dg = make_unique<DocGia>();
    dg->nhap(cin);
    thuVien.themDocGia(move(dg));
    daThayDoi = true;
    cout << "=> Da them doc gia.\n";
}

void Menu::themNhanVien() {
    auto nv = make_unique<NhanVien>();
    nv->nhap(cin);
    thuVien.themNhanVien(move(nv));
    daThayDoi = true;
    cout << "=> Da them nhan vien.\n";
}

void Menu::hienThiNguoiDung() const {
    // Gom ca hai loai vao mot danh sach con tro lop cha -> minh hoa da hinh
    vector<const NguoiDung*> tatCa;
    for (const auto& dg : thuVien.getDsDocGia()) tatCa.push_back(dg.get());
    for (const auto& nv : thuVien.getDsNhanVien()) tatCa.push_back(nv.get());
    for (const NguoiDung* nd : tatCa) cout << "[" << nd->getVaiTro() << "] " << *nd;
}

void Menu::dongTienPhat() {
    string ma = nhapChuoi(cin, "Ma doc gia: ");
    DocGia* dg = thuVien.timDocGia(ma);
    if (!dg) throw KhongTimThayException{"doc gia", ma};
    cout << "  So no hien tai: " << tien(dg->getTienPhatNo()) << '\n';
    if (dg->getTienPhatNo() <= 0) return;
    dg->dongTienPhat(nhapSoThuc(cin, "  So tien dong: ", 0, 1e10));
    daThayDoi = true;
    cout << "=> Con no: " << tien(dg->getTienPhatNo()) << '\n';
}

void Menu::kiemKeKho() const {
    string ma = nhapChuoi(cin, "Ma nhan vien kiem ke: ");
    NhanVien* nv = thuVien.timNhanVien(ma);
    if (!nv) throw KhongTimThayException{"nhan vien", ma};
    nv->kiemKeKho(cout, thuVien.getDsBanSao());
}

// ======================= MUON / TRA =======================

void Menu::menuMuonTra() {
    while (true) {
        tieuDe("MUON / TRA");
        cout << " 1. Muon sach\n 2. Tra sach\n 3. Bao mat sach\n 4. Danh sach phieu muon\n"
                " 5. Phieu qua han\n 0. Quay lai\n";
        switch (nhapSoNguyen(cin, "Chon: ", 0, 5)) {
            case 1: thucHien([this] { muonSach(); }); break;
            case 2: thucHien([this] { traSach(); }); break;
            case 3: thucHien([this] { baoMat(); }); break;
            case 4: thucHien([this] { hienThiPhieu(false); }); break;
            case 5: thucHien([this] { hienThiPhieu(true); }); break;
            case 0: return;
        }
    }
}

void Menu::muonSach() {
    string dg = nhapChuoi(cin, "Ma doc gia: ");
    string bs = nhapChuoi(cin, "Ma ban sao: ");
    string nv = nhapChuoi(cin, "Ma nhan vien xu ly: ");
    int soNgay = nhapSoNguyen(cin, "So ngay muon (1-60): ", 1, 60);
    PhieuMuon* p = thuVien.muonSach(dg, bs, nv, soNgay);
    daThayDoi = true;
    cout << "=> Tao phieu " << p->getMaPhieu() << " | Han tra: " << p->getHanTra()
         << " | Phi muon: " << tien(p->getPhiMuon()) << '\n';
}

void Menu::traSach() {
    string ma = nhapChuoi(cin, "Ma phieu muon: ");
    string nv = nhapChuoi(cin, "Ma nhan vien nhan tra: ");
    double phat = thuVien.traSach(ma, nv);
    daThayDoi = true;
    cout << "=> Da tra sach.";
    if (phat > 0) cout << " Qua han, tien phat: " << tien(phat) << " (da cong vao no doc gia)";
    cout << '\n';
}

void Menu::baoMat() {
    string ma = nhapChuoi(cin, "Ma ban sao bi mat: ");
    if (!xacNhan(cin, "Xac nhan bao mat ban sao " + ma + "?")) return;
    double boiThuong = thuVien.baoMatTaiLieu(ma);
    daThayDoi = true;
    cout << "=> Tien boi thuong: " << tien(boiThuong) << " (da cong vao no doc gia)\n";
}

void Menu::hienThiPhieu(bool chiQuaHan) const {
    PhieuMuon::inTieuDe(cout);
    if (chiQuaHan) {
        auto ds = thuVien.dsPhieuQuaHan();
        if (ds.empty()) cout << "  (Khong co phieu qua han)\n";
        for (const PhieuMuon* p : ds) cout << *p;
    } else {
        for (const auto& p : thuVien.getDsPhieuMuon()) cout << *p;
    }
}

// ======================= KHAC =======================

void Menu::menuChinhSachPhat() {
    thucHien([this] {
        cout << "Hien tai: " << thuVien.getChinhSachPhat().ten() << '\n'
             << "  1. Phat co dinh theo ngay\n  2. Phat theo % gia tai lieu\n";
        if (nhapSoNguyen(cin, "  Chon: ", 1, 2) == 1) {
            double muc = nhapSoThuc(cin, "  Muc phat moi ngay (VND): ", 0, 1e6);
            thuVien.setChinhSachPhat(make_unique<PhatCoDinhTheoNgay>(muc));
        } else {
            double pt = nhapSoThuc(cin, "  Ti le % moi ngay (vd 2): ", 0, 100);
            thuVien.setChinhSachPhat(make_unique<PhatTheoPhanTramGia>(pt / 100));
        }
        daThayDoi = true;
        cout << "=> Da doi sang: " << thuVien.getChinhSachPhat().ten() << '\n';
    });
}

bool Menu::luu() {
    bool thanhCong = false;
    thucHien([&] {
        thuVien.ghiFile();
        thanhCong = true;
        daThayDoi = false;
        cout << "=> Da luu vao thu muc '" << thuVien.getThuMucDuLieu() << "'.\n";
    });
    return thanhCong;
}
