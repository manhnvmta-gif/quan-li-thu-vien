# Hệ thống Quản lý Thư viện – C++ OOP

Chương trình console quản lý thư viện, cài đặt theo sơ đồ lớp UML của đề bài. Dự án dùng các kiến thức từ Bài 1 đến Bài 10 của học phần, và đáp ứng 7 yêu cầu bắt buộc của đồ án (Bài 10.4.2).

---

## 1. Cấu trúc thư mục

```
QuanLyThuVien/
├── CMakeLists.txt        # build bằng CMake (VS Code, CLion, Visual Studio)
├── Makefile              # build nhanh bằng lệnh make
├── chay.bat              # Windows: bấm đúp để biên dịch + chạy
├── .vscode/tasks.json    # VS Code: Ctrl+Shift+B để biên dịch
├── README.md
├── data/                 # dữ liệu mẫu (text, phân cách bởi '|')
│   ├── tailieu.txt   bansao.txt   docgia.txt   nhanvien.txt   phieumuon.txt
│   └── chinhsachphat.txt     (tự tạo khi lưu)
├── include/              # file .h – khai báo lớp
│   ├── Interfaces.h          ILuuTru, IHienThi (interface)
│   ├── TaiLieu.h             lớp trừu tượng
│   ├── GiaoTrinh.h  SachThamKhao.h  TapChiChuyenNganh.h
│   ├── TaiLieuFactory.h      mẫu Factory
│   ├── BanSaoTaiLieu.h
│   ├── NguoiDung.h           lớp trừu tượng
│   ├── DocGia.h  NhanVien.h
│   ├── PhieuMuon.h
│   ├── ChinhSachPhat.h       mẫu Strategy
│   ├── ThuVien.h             lớp điều phối, sở hữu dữ liệu
│   ├── Menu.h                giao diện console
│   ├── Date.h                ngày tháng + nạp chồng toán tử
│   ├── Exceptions.h          cây ngoại lệ riêng
│   └── TienIch.h             nhập liệu an toàn + function template
└── src/                  # file .cpp – cài đặt, main.cpp
```

---

## 2. Yêu cầu cài đặt

Chỉ cần một trình biên dịch hỗ trợ **C++17** trở lên (đề cho phép đến C++23):

| Hệ điều hành | Gợi ý |
|---|---|
| Windows | **MinGW-w64 (g++ ≥ 9)** cài qua MSYS2, hoặc **Visual Studio 2019/2022** (chọn workload "Desktop development with C++") |
| Linux | `sudo apt install g++ make cmake` |
| macOS | `xcode-select --install` (có sẵn clang++) |

Kiểm tra: mở terminal, gõ `g++ --version`.

---

## 3. Cách chạy

> **Quan trọng:** chạy chương trình từ **thư mục gốc dự án** (nơi có thư mục `data/`) để chương trình tìm thấy dữ liệu mẫu. Nếu chạy trong thư mục `build/`, chương trình tự tìm `../data`.

### Cách nhanh nhất trên Windows – bấm đúp `chay.bat`

File `chay.bat` tự biên dịch mọi file trong `src` rồi chạy chương trình (máy cần có g++).

### Mở bằng VS Code

*File → Open Folder…* rồi chọn thư mục dự án. Dự án có sẵn `.vscode/tasks.json`:
- `Ctrl+Shift+B`: biên dịch.
- *Terminal → Run Task… → Run*: biên dịch rồi chạy.

### Cách 1 – Một lệnh g++ (nhanh nhất, mọi hệ điều hành)

Mở terminal tại thư mục `QuanLyThuVien`:

```bash
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o QuanLyThuVien
./QuanLyThuVien            # Windows: QuanLyThuVien.exe
```

Trên **Windows PowerShell**, `src/*.cpp` không tự mở rộng được, nên dùng:

```powershell
g++ -std=c++17 -Wall -Iinclude (Get-ChildItem src\*.cpp).FullName -o QuanLyThuVien.exe
.\QuanLyThuVien.exe
```

(Hoặc mở **Git Bash** / **MSYS2** rồi dùng đúng lệnh như Linux.)

### Cách 2 – Makefile (Linux / macOS / MSYS2)

```bash
make        # biên dịch
make run    # biên dịch + chạy
make clean  # xoá file chạy
```

### Cách 3 – CMake (dùng được với VS Code, CLion)

```bash
cmake -S . -B build
cmake --build build
./build/QuanLyThuVien       # Windows: build\Debug\QuanLyThuVien.exe (Visual Studio) hoặc build\QuanLyThuVien.exe (MinGW)
```

**VS Code:** cài extension *C/C++* và *CMake Tools*, mở thư mục dự án, chọn kit trình biên dịch, bấm **Build** rồi **Run** trên thanh trạng thái.

### Cách 4 – Visual Studio 2022

1. *File → Open → Folder…* rồi chọn thư mục `QuanLyThuVien` (VS tự nhận `CMakeLists.txt`).
2. Chọn target `QuanLyThuVien.exe` ở ô *Select Startup Item*, bấm **F5**.
3. Nếu chương trình báo không thấy dữ liệu, có hai cách: chép thư mục `data` vào cạnh file `.exe`, hoặc truyền đường dẫn làm tham số (xem bên dưới).

### Chỉ định thư mục dữ liệu khác

```bash
./QuanLyThuVien duong/dan/toi/thu_muc_du_lieu
```

Nếu thư mục rỗng, chương trình khởi động với thư viện trống. Bạn nhập dữ liệu rồi chọn **7. Lưu dữ liệu**.

---

## 4. Kịch bản demo gợi ý (≈ 5 phút)

Dữ liệu mẫu có sẵn: 8 tài liệu (3 loại), 10 bản sao, 3 độc giả, 2 nhân viên, 3 phiếu mượn. Phiếu `PM0001` đã **quá hạn**.

1. **1 → 5**: xem danh sách tài liệu. Đa hình: mỗi loại in phần "Chi tiết" khác nhau.
2. **1 → 4 → 2**, nhập `code`: tìm theo tên hoặc tác giả, ra *Clean Code*.
3. **4 → 5**: xem phiếu quá hạn (`PM0001`).
4. **4 → 1**: mượn `DG003`, `BS006`, `NV002`, 7 ngày. Chương trình tạo phiếu `PM0004` và in phí mượn.
5. **4 → 1**: thử mượn `BS002` (đang được mượn) để thấy **ngoại lệ** `BanSaoKhongSanSang`.
6. **4 → 2**: trả `PM0001`, nhân viên nhận trả `NV002`. Chương trình tự tính **tiền phạt quá hạn** và cộng vào nợ độc giả.
7. **6**: đổi chính sách phạt sang "% giá tài liệu" (**Strategy**), rồi trả hoặc báo mất sách để thấy cách tính đổi.
8. **4 → 3**: báo mất `BS003`. Tiền bồi thường bằng 150% giá cộng phạt quá hạn.
9. **5**: thống kê (map, sort, count_if, accumulate).
10. **3 → 5**: nhân viên kiểm kê kho.
11. **7**: lưu, rồi thoát và chạy lại để thấy dữ liệu được giữ nguyên.

---

## 5. Đối chiếu kiến thức với bài giảng

| Bài | Kiến thức | Áp dụng ở đâu |
|---|---|---|
| 2 | C++ hiện đại: `auto`, khởi tạo `{}`, range-for, tham chiếu `const&`, structured binding | khắp dự án |
| 3.1–3.2 | Lớp, đóng gói, hàm tạo (danh sách khởi tạo), hàm huỷ | mọi lớp; thuộc tính `private/protected` + getter/setter có kiểm tra |
| 3.3 | **RAII & smart pointer** | `ThuVien` sở hữu mọi đối tượng bằng `std::unique_ptr`, tạo bằng `make_unique`, **không có `new/delete`**; `ofstream/ifstream` tự đóng file |
| 4 | Nạp chồng toán tử | `Date`: `-` (số ngày chênh), `+`, `<`, `==`, `<<`, `>>`; `operator<<` chung cho mọi `IHienThi` |
| 5.1 | Kế thừa | `TaiLieu` → 3 lớp con; `NguoiDung` → `DocGia`, `NhanVien` (gọi lại `TaiLieu::nhap/ghiFile` từ lớp con) |
| 5.2 | Đa kế thừa | mỗi lớp thực thể kế thừa **2 interface** `ILuuTru` + `IHienThi` |
| 6.1 | Đa hình, hàm ảo, `override`, **huỷ ảo** | `hienThi`, `tinhPhiMuon`, `nhap`, `ghiFile`… gọi qua con trỏ lớp cha |
| 6.2 | Lớp trừu tượng, interface | `TaiLieu`, `NguoiDung`, `IChinhSachPhat`, `ILuuTru`, `IHienThi` |
| 7 | Ngoại lệ | `Exceptions.h`: 8 lớp kế thừa `runtime_error`, có lớp mang dữ liệu phụ; `Menu::thucHien` bắt theo thứ tự cụ thể → tổng quát, bắt bằng `const&`, ném lại `throw;` |
| 8 | Luồng nhập/xuất | `getline` (tránh lỗi `>>` rồi `getline`), `setw/left/right`, `istringstream/ostringstream`, `ifstream/ofstream`, kiểm tra mở file |
| 9.1 | Template | `tienich::timTheoMa<T>`, `ghiDanhSach<T>`, `docDanhSach<T>` dùng chung cho 5 loại đối tượng |
| 9.2 | STL & lambda | `vector`, `map`, `find_if`, `any_of`, `count_if`, `sort`, `accumulate`, `remove/remove_if + erase`, `transform` |
| 10.1 | SOLID | SRP: `Menu` (giao diện) tách khỏi `ThuVien` (nghiệp vụ); OCP: thêm loại tài liệu chỉ cần sửa Factory; DIP: `ThuVien` phụ thuộc `IChinhSachPhat`, không phụ thuộc lớp cụ thể |
| 10.2 | Design Pattern | **Factory** (`TaiLieuFactory`, dùng khi thêm tài liệu và khi đọc file); **Strategy** (`IChinhSachPhat`, đổi lúc chạy ở menu 6) |

---

## 6. Điểm khác so với sơ đồ UML (và lý do)

| Trong UML | Trong code | Lý do |
|---|---|---|
| `vector<TaiLieu*>`… | `vector<unique_ptr<TaiLieu>>` | Đồ án bắt buộc RAII, không `new/delete` thủ công. Các hàm `timTheoMa…` vẫn trả `TaiLieu*`, nhưng đó là **con trỏ quan sát, không sở hữu** |
| `themTaiLieu(tl: TaiLieu*)` | `themTaiLieu(unique_ptr<TaiLieu>)` | Thể hiện rõ việc **chuyển quyền sở hữu** vào thư viện |
| `PhieuMuon::tinhTienPhat()` | `tinhTienPhat(const IChinhSachPhat&, double gia)` | Tách cách tính phạt thành **Strategy**; cần giá tài liệu để phạt theo % |
| `PhieuMuon::xuLyMatSach()` | `xuLyMatSach(chinhSach, gia)` | Bồi thường tính theo giá tài liệu |
| `TapChi…::chuyenNganhVatLy` | `chuyenNganh` | Tạp chí có thể thuộc nhiều ngành |
| `ThuVien::traSach(maPhieu)` | `traSach(maPhieu, maNhanVien)` | Ghi nhận đúng nhân viên nhận sách trả |
| — | `PhieuMuon::phiMuon` | Lưu phí mượn đã thu để thống kê |
| — | `DocGia::themNoPhat`, `NhanVien::soGiaoDich` | Để lưu tiền phạt và số lượt nhân viên đã xử lý |
| — | `IChinhSachPhat`, `TaiLieuFactory`, `ILuuTru`, `IHienThi`, `Date`, `Menu` | Bổ sung để đáp ứng yêu cầu Pattern / SOLID. Nên **vẽ thêm vào UML** khi nộp |

## 7. Quy tắc nghiệp vụ

- Một độc giả mượn tối đa **5** cuốn (`DocGia::MAX_MUON`). Nếu nợ quá **50.000đ** thì không được mượn thêm.
- Phí mượn theo ngày: giáo trình 1.000đ, sách tham khảo 2.000đ (sách ngoại văn ×1,5), tạp chí 1.500đ. Phí thu ngay khi mượn, được lưu trong phiếu và cộng vào thống kê, không tính vào nợ phạt.
- Phạt quá hạn mặc định là 5.000đ/ngày. Có thể đổi sang phạt theo % giá tài liệu mỗi ngày, tối đa 100% giá. Chính sách đang chọn được lưu cùng dữ liệu.
- Mọi khoản tiền được làm tròn đến đồng.
- Mất sách: bồi thường 150% giá, cộng thêm phạt quá hạn nếu có.
- Không xoá được tài liệu đang có bản sao được mượn.

## 8. Lưu ý

- Giao diện dùng **tiếng Việt không dấu** để bảng căn cột đúng và tránh lỗi font trên console Windows. Khi nhập dữ liệu, bạn cũng nên gõ không dấu.
- Không nhập ký tự `|` vì nó là ký tự phân cách trong file dữ liệu. Chương trình sẽ yêu cầu nhập lại nếu gặp ký tự này.
- File dữ liệu có thể sửa tay bằng Notepad. Dòng sai định dạng, trùng mã hoặc tham chiếu tới mã không tồn tại sẽ bị bỏ qua kèm cảnh báo. Khi lưu, các dòng này được giữ nguyên ở cuối file để bạn sửa lại.
- Mã mới chỉ gồm chữ không dấu, số, `-` và `_`.
- Nếu thư mục dữ liệu thiếu một vài file, chương trình báo lỗi và dừng để không ghi đè mất các file còn lại.
- Khi lưu, dữ liệu được ghi ra file `.tmp` trước rồi mới thay file thật.
