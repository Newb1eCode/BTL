#include "DienThoai.h"

using namespace std;

// ============================================================
// 1. KHỞI TẠO, TẠO NODE, GIẢI PHÓNG BỘ NHỚ & ĐẾM SỐ LƯỢNG
// ============================================================

void khoiTaoDS_DT(DanhSachDT& ds) {
    ds.head = nullptr;
}

NodeDT* taoNodeDT(const DienThoai& dt) {
    NodeDT* p = new NodeDT; // Cấp phát động 1 node mới trên Heap
    p->data = dt;
    p->next = nullptr;
    return p;
}

void giaiPhongDS_DT(DanhSachDT& ds) {
    // Duyệt từ đầu đến cuối, lưu lại node hiện tại trước khi dịch head sang node kế tiếp
    while (ds.head != nullptr) {
        NodeDT* temp = ds.head;
        ds.head = ds.head->next;
        delete temp; // Giải phóng bộ nhớ tránh rò rỉ (memory leak)
    }
}

int demSoDT(const DanhSachDT& ds) {
    int dem = 0;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        dem++;
    }
    return dem;
}

// ============================================================
// 2. NHẬP - IN DANH SÁCH & ĐỌC - LƯU FILE (.txt)
// ============================================================

void nhapThongTinDT(DienThoai& dt, const DanhSachDT& ds, bool kiemTraTrungMa) {
    if (kiemTraTrungMa) {
        while (true) {
            dt.maDT = nhapChuoiKhongRong("  Nhap ma dien thoai (VD: DT09): ");
            if (dt.maDT.find(' ') != string::npos) {
                cout << "  [!] Ma dien thoai khong duoc chua khoang trang!\n";
            } else if (timDTTheoMa(ds, dt.maDT) != nullptr) {
                cout << "  [!] Ma dien thoai '" << dt.maDT << "' da ton tai! Vui long nhap ma khac.\n";
            } else {
                break;
            }
        }
    }

    dt.tenDT = nhapChuoiKhongRong("  Nhap ten dien thoai: ");
    dt.hangSX = nhapChuoiKhongRong("  Nhap hang san xuat: ");
    dt.ram = nhapSoNguyen("  Nhap dung luong RAM (GB, 1-64): ", 1, 64);
    dt.boNho = nhapSoNguyen("  Nhap bo nho trong (GB, 16-2048): ", 16, 2048);
    dt.giaBan = nhapSoThuc("  Nhap gia ban (VND, >= 1000): ", 1000);
    dt.soLuongTon = nhapSoNguyen("  Nhap so luong ton kho (>= 0): ", 0, 100000);
    dt.namSX = nhapSoNguyen("  Nhap nam san xuat (2000-2030): ", 2000, 2030);
}

void nhapDS_DT(DanhSachDT& ds) {
    int n = nhapSoNguyen("Nhap so luong dien thoai muon them: ", 1, 100);
    for (int i = 1; i <= n; i++) {
        cout << "\n--- Nhap dien thoai thu " << i << "/" << n << " ---\n";
        DienThoai dt;
        nhapThongTinDT(dt, ds, true);
        themCuoiDT(ds, dt);
    }
    cout << "=> Da nhap xong " << n << " dien thoai.\n";
}

void inTieuDeDT() {
    cout << string(106, '-') << "\n";
    cout << left
         << setw(8)  << "Ma DT"
         << setw(28) << "Ten Dien Thoai"
         << setw(13) << "Hang SX"
         << right
         << setw(7)  << "RAM"
         << setw(9)  << "Bo Nho"
         << setw(18) << "Gia Ban (VND)"
         << setw(11) << "Ton Kho"
         << setw(10) << "Nam SX" << "\n";
    cout << string(106, '-') << "\n";
}

void inMotDT(const DienThoai& dt) {
    cout << left
         << setw(8)  << dt.maDT
         << setw(28) << dt.tenDT
         << setw(13) << dt.hangSX
         << right
         << setw(5)  << dt.ram << "GB"
         << setw(7)  << dt.boNho << "GB"
         << setw(18) << dinhDangTien(dt.giaBan)
         << setw(11) << dt.soLuongTon
         << setw(10) << dt.namSX << "\n";
}

void inDS_DT(const DanhSachDT& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach dien thoai dang rong!\n";
        return;
    }
    inTieuDeDT();
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        inMotDT(p->data);
    }
    cout << string(106, '-') << "\n";
    cout << "Tong cong: " << demSoDT(ds) << " mau dien thoai.\n";
}

bool docFileDT(DanhSachDT& ds, const string& tenFile) {
    ifstream f(tenFile.c_str());
    if (!f.is_open()) {
        return false;
    }

    // Giải phóng dữ liệu cũ trước khi nạp mới từ file
    giaiPhongDS_DT(ds);

    string dong;
    while (getline(f, dong)) {
        dong = xoaKhoangTrang(dong);
        if (dong.empty()) continue;

        string truong[8];
        int soTruong = tachDongTheoDauGach(dong, truong, 8);
        if (soTruong < 8) continue; // Bỏ qua dòng sai định dạng

        DienThoai dt;
        dt.maDT       = truong[0];
        dt.tenDT      = truong[1];
        dt.hangSX     = truong[2];
        dt.ram        = chuoiSangInt(truong[3]);
        dt.boNho      = chuoiSangInt(truong[4]);
        dt.giaBan     = chuoiSangDouble(truong[5]);
        dt.soLuongTon = chuoiSangInt(truong[6]);
        dt.namSX      = chuoiSangInt(truong[7]);

        // Tránh nạp trùng mã nếu file có dữ liệu lặp
        if (timDTTheoMa(ds, dt.maDT) == nullptr) {
            themCuoiDT(ds, dt);
        }
    }

    f.close();
    return true;
}

bool luuFileDT(const DanhSachDT& ds, const string& tenFile) {
    ofstream f(tenFile.c_str());
    if (!f.is_open()) {
        return false;
    }

    // Lưu mỗi điện thoại trên 1 dòng, phân cách bằng ký tự '|'
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        long long giaLuu = (long long)(p->data.giaBan + 0.5); // Tránh ghi dạng khoa học 2.99e+07
        f << p->data.maDT << "|"
          << p->data.tenDT << "|"
          << p->data.hangSX << "|"
          << p->data.ram << "|"
          << p->data.boNho << "|"
          << giaLuu << "|"
          << p->data.soLuongTon << "|"
          << p->data.namSX << "\n";
    }

    f.close();
    return true;
}

// ============================================================
// 3. THÊM (ĐẦU / CUỐI / VỊ TRÍ BẤT KỲ), SỬA, XOÁ
// ============================================================

void themDauDT(DanhSachDT& ds, const DienThoai& dt) {
    NodeDT* p = taoNodeDT(dt);
    // Cho node mới trỏ tới head cũ, sau đó cập nhật head sang node mới
    p->next = ds.head;
    ds.head = p;
}

void themCuoiDT(DanhSachDT& ds, const DienThoai& dt) {
    NodeDT* p = taoNodeDT(dt);
    if (ds.head == nullptr) {
        ds.head = p;
        return;
    }
    // Duyệt đến node cuối cùng (node có next == nullptr)
    NodeDT* cur = ds.head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = p;
}

bool themTaiViTriDT(DanhSachDT& ds, const DienThoai& dt, int viTri) {
    int n = demSoDT(ds);
    if (viTri < 1 || viTri > n + 1) {
        return false;
    }
    if (viTri == 1) {
        themDauDT(ds, dt);
        return true;
    }

    // Tìm node đứng ngay trước vị trí cần chèn (vị trí viTri - 1)
    NodeDT* prev = ds.head;
    for (int i = 1; i < viTri - 1; i++) {
        prev = prev->next;
    }

    NodeDT* p = taoNodeDT(dt);
    p->next = prev->next; // Nối node mới với phần phía sau
    prev->next = p;       // Nối node đứng trước với node mới
    return true;
}

void themDT(DanhSachDT& ds) {
    cout << "\n--- CHON VI TRI THEM DIEN THOAI ---\n";
    cout << "  1. Them vao DAU danh sach\n";
    cout << "  2. Them vao CUOI danh sach\n";
    cout << "  3. Them vao VI TRI BAT KY\n";
    int chon = nhapSoNguyen("  Lua chon (1-3): ", 1, 3);

    DienThoai dt;
    nhapThongTinDT(dt, ds, true);

    if (chon == 1) {
        themDauDT(ds, dt);
        cout << "=> Da them dien thoai vao DAU danh sach.\n";
    } else if (chon == 2) {
        themCuoiDT(ds, dt);
        cout << "=> Da them dien thoai vao CUOI danh sach.\n";
    } else {
        int maxViTri = demSoDT(ds) + 1;
        int viTri = nhapSoNguyen("  Nhap vi tri muon chen (1.." + intSangChuoi(maxViTri) + "): ", 1, maxViTri);
        if (themTaiViTriDT(ds, dt, viTri)) {
            cout << "=> Da them dien thoai tai vi tri " << viTri << ".\n";
        }
    }
}

bool suaDT(DanhSachDT& ds, const string& maDT) {
    NodeDT* p = timDTTheoMa(ds, maDT);
    if (p == nullptr) {
        return false;
    }

    cout << "\nThong tin hien tai cua dien thoai:\n";
    inTieuDeDT();
    inMotDT(p->data);
    cout << string(106, '-') << "\n";

    cout << "Nhap thong tin moi (giu nguyen ma " << p->data.maDT << "):\n";
    DienThoai moi = p->data;
    nhapThongTinDT(moi, ds, false); // Không nhập lại mã
    p->data = moi;
    return true;
}

bool xoaDT(DanhSachDT& ds, const string& maDT) {
    if (ds.head == nullptr) return false;

    // Trường hợp 1: Node cần xoá nằm ngay đầu danh sách
    if (bangNhauKhongPhanBietHoaThuong(ds.head->data.maDT, maDT)) {
        NodeDT* temp = ds.head;
        ds.head = ds.head->next;
        delete temp;
        return true;
    }

    // Trường hợp 2: Duyệt tìm node cần xoá và giữ lại con trỏ đứng ngay trước nó (prev)
    NodeDT* prev = ds.head;
    NodeDT* cur = ds.head->next;
    while (cur != nullptr) {
        if (bangNhauKhongPhanBietHoaThuong(cur->data.maDT, maDT)) {
            prev->next = cur->next; // Bỏ qua node cur khỏi chuỗi liên kết
            delete cur;             // Giải phóng bộ nhớ của node cur
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

// ============================================================
// 4. TÌM KIẾM
// ============================================================

NodeDT* timDTTheoMa(const DanhSachDT& ds, const string& maDT) {
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.maDT, maDT)) {
            return p;
        }
    }
    return nullptr;
}

void timDTTheoHang(const DanhSachDT& ds, const string& hangSX) {
    bool timThay = false;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (chuaChuoiCon(p->data.hangSX, hangSX)) {
            if (!timThay) {
                inTieuDeDT();
                timThay = true;
            }
            inMotDT(p->data);
        }
    }
    if (!timThay) {
        cout << "  [i] Khong tim thay dien thoai nao cua hang '" << hangSX << "'.\n";
    } else {
        cout << string(106, '-') << "\n";
    }
}

void timDTTheoTen(const DanhSachDT& ds, const string& tuKhoa) {
    bool timThay = false;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (chuaChuoiCon(p->data.tenDT, tuKhoa)) {
            if (!timThay) {
                inTieuDeDT();
                timThay = true;
            }
            inMotDT(p->data);
        }
    }
    if (!timThay) {
        cout << "  [i] Khong tim thay dien thoai nao co ten chua '" << tuKhoa << "'.\n";
    } else {
        cout << string(106, '-') << "\n";
    }
}

// ============================================================
// 5. SẮP XẾP TỰ CÀI ĐẶT TRÊN DANH SÁCH LIÊN KẾT ĐƠN
// ============================================================

// Hàm phụ trợ hoán đổi dữ liệu của 2 node (giữ nguyên liên kết next)
static void hoanDoiDT(DienThoai& a, DienThoai& b) {
    DienThoai temp = a;
    a = b;
    b = temp;
}

// Selection Sort: Sắp xếp theo giá bán tăng dần — Độ phức tạp O(n^2)
void sapXepDTTheoGiaTang(DanhSachDT& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    for (NodeDT* i = ds.head; i->next != nullptr; i = i->next) {
        NodeDT* minNode = i;
        for (NodeDT* j = i->next; j != nullptr; j = j->next) {
            if (j->data.giaBan < minNode->data.giaBan) {
                minNode = j;
            }
        }
        if (minNode != i) {
            hoanDoiDT(i->data, minNode->data);
        }
    }
}

// Bubble Sort: Sắp xếp theo tên điện thoại A -> Z (không phân biệt hoa/thường) — O(n^2)
void sapXepDTTheoTenAZ(DanhSachDT& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    bool daHoanDoi;
    NodeDT* gioiHan = nullptr; // Các phần tử từ gioiHan trở về sau đã đúng vị trí
    do {
        daHoanDoi = false;
        NodeDT* p = ds.head;
        while (p->next != gioiHan) {
            if (chuyenChuThuong(p->data.tenDT) > chuyenChuThuong(p->next->data.tenDT)) {
                hoanDoiDT(p->data, p->next->data);
                daHoanDoi = true;
            }
            p = p->next;
        }
        gioiHan = p;
    } while (daHoanDoi);
}

// Selection Sort: Sắp xếp theo số lượng tồn kho giảm dần — O(n^2)
void sapXepDTTheoTonGiam(DanhSachDT& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    for (NodeDT* i = ds.head; i->next != nullptr; i = i->next) {
        NodeDT* maxNode = i;
        for (NodeDT* j = i->next; j != nullptr; j = j->next) {
            if (j->data.soLuongTon > maxNode->data.soLuongTon) {
                maxNode = j;
            }
        }
        if (maxNode != i) {
            hoanDoiDT(i->data, maxNode->data);
        }
    }
}

// ============================================================
// 6. TÌM LỚN NHẤT / NHỎ NHẤT (MAX / MIN)
// ============================================================

void timDTGiaCaoNhat(const DanhSachDT& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach dien thoai dang rong!\n";
        return;
    }

    // Bước 1: Tìm mức giá cao nhất
    double maxGia = ds.head->data.giaBan;
    for (NodeDT* p = ds.head->next; p != nullptr; p = p->next) {
        if (p->data.giaBan > maxGia) {
            maxGia = p->data.giaBan;
        }
    }

    // Bước 2: In tất cả điện thoại cùng đạt mức giá cao nhất
    cout << "\nDien thoai co GIA CAO NHAT (" << dinhDangTien(maxGia) << " VND):\n";
    inTieuDeDT();
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.giaBan == maxGia) {
            inMotDT(p->data);
        }
    }
    cout << string(106, '-') << "\n";
}

void timDTGiaThapNhat(const DanhSachDT& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach dien thoai dang rong!\n";
        return;
    }

    double minGia = ds.head->data.giaBan;
    for (NodeDT* p = ds.head->next; p != nullptr; p = p->next) {
        if (p->data.giaBan < minGia) {
            minGia = p->data.giaBan;
        }
    }

    cout << "\nDien thoai co GIA THAP NHAT (" << dinhDangTien(minGia) << " VND):\n";
    inTieuDeDT();
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.giaBan == minGia) {
            inMotDT(p->data);
        }
    }
    cout << string(106, '-') << "\n";
}

// ============================================================
// 7. TÍNH TỔNG / TRUNG BÌNH / ĐẾM
// ============================================================

int tinhTongTonKhoDT(const DanhSachDT& ds) {
    int tong = 0;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        tong += p->data.soLuongTon;
    }
    return tong;
}

double tinhGiaTrungBinhDT(const DanhSachDT& ds) {
    int dem = 0;
    double tongGia = 0.0;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        tongGia += p->data.giaBan;
        dem++;
    }
    if (dem == 0) return 0.0;
    return tongGia / dem;
}

int demDTTheoHang(const DanhSachDT& ds, const string& hangSX) {
    int dem = 0;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.hangSX, hangSX)) {
            dem++;
        }
    }
    return dem;
}

// ============================================================
// 8. THỐNG KÊ THEO ĐIỀU KIỆN
// ============================================================

void thongKeDTTheoKhoangGia(const DanhSachDT& ds, double giaMin, double giaMax) {
    if (giaMin > giaMax) {
        double temp = giaMin;
        giaMin = giaMax;
        giaMax = temp;
    }

    int dem = 0;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.giaBan >= giaMin && p->data.giaBan <= giaMax) {
            if (dem == 0) {
                cout << "\nDanh sach dien thoai co gia tu " << dinhDangTien(giaMin)
                     << " den " << dinhDangTien(giaMax) << " VND:\n";
                inTieuDeDT();
            }
            inMotDT(p->data);
            dem++;
        }
    }

    if (dem == 0) {
        cout << "  [i] Khong co dien thoai nao trong khoang gia nay.\n";
    } else {
        cout << string(106, '-') << "\n";
        cout << "Co " << dem << " mau dien thoai thoa man dieu kien.\n";
    }
}

void thongKeDTSapHetHang(const DanhSachDT& ds, int nguongTon) {
    int dem = 0;
    for (NodeDT* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.soLuongTon < nguongTon) {
            if (dem == 0) {
                cout << "\nDanh sach dien thoai SAP HET HANG (ton kho < " << nguongTon << "):\n";
                inTieuDeDT();
            }
            inMotDT(p->data);
            dem++;
        }
    }

    if (dem == 0) {
        cout << "  [i] Khong co dien thoai nao sap het hang (ton < " << nguongTon << ").\n";
    } else {
        cout << string(106, '-') << "\n";
        cout << "Co " << dem << " mau dien thoai can nhap them hang.\n";
    }
}
