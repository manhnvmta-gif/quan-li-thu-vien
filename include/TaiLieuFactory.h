#pragma once
// ============================================================
//  TaiLieuFactory.h - MAU FACTORY (Bai 10.3)
//  Tao doi tuong tai lieu theo ten loai. Them loai moi chi can
//  dang ky them 1 dong trong bang -> dap ung OCP.
// ============================================================
#include <memory>
#include <string>
#include <vector>
#include "TaiLieu.h"

class TaiLieuFactory {
public:
    // Nem DuLieuKhongHopLeException neu loai khong ton tai
    static std::unique_ptr<TaiLieu> tao(const std::string& loai);
    static std::vector<std::string> cacLoai();
};
