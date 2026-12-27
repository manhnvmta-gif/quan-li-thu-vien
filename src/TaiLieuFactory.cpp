#include "TaiLieuFactory.h"
#include <functional>
#include <map>
#include "Exceptions.h"
#include "GiaoTrinh.h"
#include "SachThamKhao.h"
#include "TapChiChuyenNganh.h"

using namespace std;

namespace {
using HamTao = function<unique_ptr<TaiLieu>()>;

// Bang dang ky: ten loai -> ham tao. Them loai moi = them 1 dong.
const map<string, HamTao>& bangDangKy() {
    static const map<string, HamTao> bang{
        {"GiaoTrinh", [] { return make_unique<GiaoTrinh>(); }},
        {"SachThamKhao", [] { return make_unique<SachThamKhao>(); }},
        {"TapChiChuyenNganh", [] { return make_unique<TapChiChuyenNganh>(); }},
    };
    return bang;
}
}  // namespace

unique_ptr<TaiLieu> TaiLieuFactory::tao(const string& loai) {
    auto it = bangDangKy().find(loai);
    if (it == bangDangKy().end())
        throw DuLieuKhongHopLeException{"Loai tai lieu khong ho tro: " + loai};
    return it->second();
}

vector<string> TaiLieuFactory::cacLoai() {
    vector<string> kq;
    for (const auto& [ten, ham] : bangDangKy()) kq.push_back(ten);   // structured binding (C++17)
    return kq;
}
