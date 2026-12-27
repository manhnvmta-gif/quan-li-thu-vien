
#ifdef _WIN32
#include <windows.h>
#endif
#include <filesystem>
#include <iostream>
#include "Exceptions.h"
#include "Menu.h"
#include "ThuVien.h"

using namespace std;

namespace fs = filesystem;

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        // Tim thu muc du lieu: tham so dong lenh > ./data > ../data (khi chay trong build/)
        string thuMuc = argc > 1 ? argv[1] : "data";
        if (argc <= 1 && !fs::exists(thuMuc) && fs::exists("../data")) thuMuc = "../data";
        if (!fs::exists(thuMuc)) fs::create_directories(thuMuc);

        ThuVien thuVien{thuMuc};   // doi tuong tren stack: tu huy khi het pham vi (RAII)
        if (thuVien.docFile())
            cout << "Da tai du lieu tu '" << thuMuc << "': " << thuVien.getDsTaiLieu().size()
                 << " tai lieu, " << thuVien.getDsBanSao().size() << " ban sao, "
                 << thuVien.getDsDocGia().size() << " doc gia.\n";
        else
            cout << "Chua co du lieu trong '" << thuMuc << "' -> bat dau voi thu vien rong.\n";

        Menu menu{thuVien};
        menu.chay();
    } catch (const LoiFileException& e) {   // khong chay tiep, tranh luu de mat du lieu
        cerr << "[Loi] " << e.what() << "\nHay khoi phuc file (hoac tao file rong) roi chay lai.\n";
        return 1;
    } catch (const exception& e) {   // luoi an toan cuoi cung
        cerr << "[Loi nghiem trong] " << e.what() << '\n';
        return 1;
    }
    return 0;
}
