#include "KhachHang.h"

using namespace std;

// ============================================================
// 1. KHỞI TẠO, TẠO NODE, GIẢI PHÓNG BỘ NHỚ & ĐẾM SỐ LƯỢNG
// ============================================================

void khoiTaoDS_KH(DanhSachKH& ds) {
    ds.head = nullptr;
}

NodeKH* taoNodeKH(const KhachHang& kh) {
    NodeKH* p = new NodeKH; // Cấp phát động 1 node mới trên Heap
    p->data = kh;
    p->next = nullptr;
    return p;
}

void giaiPhongDS_KH(DanhSachKH& ds) {
    // Lưu node đầu vào temp, đẩy head sang node sau rồi mới delete temp
    while (ds.head != nullptr) {
        NodeKH* temp = ds.head;
        ds.head = ds.head->next;
        delete temp;
    }
}

int demSoKH(const DanhSachKH& ds) {
    int dem = 0;
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        dem++;
    }
    return dem;
}

// ============================================================
// 2. NHẬP - IN DANH SÁCH & ĐỌC - LƯU FILE (.txt)
// ============================================================

void nhapThongTinKH(KhachHang& kh, const DanhSachKH& ds, bool kiemTraTrungMa) {
    if (kiemTraTrungMa) {
        while (true) {
            kh.maKH = nhapChuoiKhongRong("  Nhap ma khach hang (VD: KH08): ");
            if (kh.maKH.find(' ') != string::npos) {
                cout << "  [!] Ma khach hang khong duoc chua khoang trang!\n";
            } else if (timKHTheoMa(ds, kh.maKH) != nullptr) {
                cout << "  [!] Ma khach hang '" << kh.maKH << "' da ton tai! Vui long nhap ma khac.\n";
            } else {
                break;
            }
        }
        kh.tongTienDaMua = 0.0; // Khách hàng mới chưa có hoá đơn
    }

    kh.hoTen = nhapChuoiKhongRong("  Nhap ho ten khach hang: ");

    while (true) {
        string sdt = nhapChuoiKhongRong("  Nhap so dien thoai (10 so, bat dau bang 0): ");
        if (!kiemTraSDT(sdt)) {
            cout << "  [!] So dien thoai khong hop le! Phai gom 10 chu so va bat dau bang '0'.\n";
            continue;
        }
        NodeKH* trung = timKHTheoSDT(ds, sdt);
        if (trung != nullptr && !bangNhauKhongPhanBietHoaThuong(trung->data.maKH, kh.maKH)) {
            cout << "  [!] So dien thoai nay da thuoc ve khach hang '" << trung->data.maKH << "'!\n";
            continue;
        }
        kh.soDienThoai = sdt;
        break;
    }

    kh.diaChi = nhapChuoiKhongRong("  Nhap dia chi: ");
}

void nhapDS_KH(DanhSachKH& ds) {
    int n = nhapSoNguyen("Nhap so luong khach hang muon them: ", 1, 100);
    for (int i = 1; i <= n; i++) {
        cout << "\n--- Nhap khach hang thu " << i << "/" << n << " ---\n";
        KhachHang kh;
        nhapThongTinKH(kh, ds, true);
        themCuoiKH(ds, kh);
    }
    cout << "=> Da nhap xong " << n << " khach hang.\n";
}

void inTieuDeKH() {
    cout << string(96, '-') << "\n";
    cout << left
         << setw(8)  << "Ma KH"
         << setw(25) << "Ho Ten"
         << setw(14) << "So Dien Thoai"
         << setw(27) << "Dia Chi"
         << right
         << setw(20) << "Tong Tien Mua (VND)" << "\n";
    cout << string(96, '-') << "\n";
}

void inMotKH(const KhachHang& kh) {
    cout << left
         << setw(8)  << kh.maKH
         << setw(25) << kh.hoTen
         << setw(14) << kh.soDienThoai
         << setw(27) << kh.diaChi
         << right
         << setw(20) << dinhDangTien(kh.tongTienDaMua) << "\n";
}

void inDS_KH(const DanhSachKH& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach khach hang dang rong!\n";
        return;
    }
    inTieuDeKH();
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        inMotKH(p->data);
    }
    cout << string(96, '-') << "\n";
    cout << "Tong cong: " << demSoKH(ds) << " khach hang.\n";
}

bool docFileKH(DanhSachKH& ds, const string& tenFile) {
    ifstream f(tenFile.c_str());
    if (!f.is_open()) {
        return false;
    }

    giaiPhongDS_KH(ds);

    string dong;
    while (getline(f, dong)) {
        dong = xoaKhoangTrang(dong);
        if (dong.empty()) continue;

        string truong[5];
        int soTruong = tachDongTheoDauGach(dong, truong, 5);
        if (soTruong < 5) continue;

        KhachHang kh;
        kh.maKH          = truong[0];
        kh.hoTen         = truong[1];
        kh.soDienThoai   = truong[2];
        kh.diaChi        = truong[3];
        kh.tongTienDaMua = chuoiSangDouble(truong[4]);

        if (timKHTheoMa(ds, kh.maKH) == nullptr) {
            themCuoiKH(ds, kh);
        }
    }

    f.close();
    return true;
}

bool luuFileKH(const DanhSachKH& ds, const string& tenFile) {
    ofstream f(tenFile.c_str());
    if (!f.is_open()) {
        return false;
    }

    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        long long tongLuu = (long long)(p->data.tongTienDaMua + 0.5);
        f << p->data.maKH << "|"
          << p->data.hoTen << "|"
          << p->data.soDienThoai << "|"
          << p->data.diaChi << "|"
          << tongLuu << "\n";
    }

    f.close();
    return true;
}

// ============================================================
// 3. THÊM (ĐẦU / CUỐI / VỊ TRÍ BẤT KỲ), SỬA, XOÁ
// ============================================================

void themDauKH(DanhSachKH& ds, const KhachHang& kh) {
    NodeKH* p = taoNodeKH(kh);
    p->next = ds.head;
    ds.head = p;
}

void themCuoiKH(DanhSachKH& ds, const KhachHang& kh) {
    NodeKH* p = taoNodeKH(kh);
    if (ds.head == nullptr) {
        ds.head = p;
        return;
    }
    NodeKH* cur = ds.head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = p;
}

bool themTaiViTriKH(DanhSachKH& ds, const KhachHang& kh, int viTri) {
    int n = demSoKH(ds);
    if (viTri < 1 || viTri > n + 1) {
        return false;
    }
    if (viTri == 1) {
        themDauKH(ds, kh);
        return true;
    }

    // Dừng lại ở node đứng ngay trước vị trí cần chèn (viTri - 1)
    NodeKH* prev = ds.head;
    for (int i = 1; i < viTri - 1; i++) {
        prev = prev->next;
    }

    NodeKH* p = taoNodeKH(kh);
    p->next = prev->next;
    prev->next = p;
    return true;
}

void themKH(DanhSachKH& ds) {
    cout << "\n--- CHON VI TRI THEM KHACH HANG ---\n";
    cout << "  1. Them vao DAU danh sach\n";
    cout << "  2. Them vao CUOI danh sach\n";
    cout << "  3. Them vao VI TRI BAT KY\n";
    int chon = nhapSoNguyen("  Lua chon (1-3): ", 1, 3);

    KhachHang kh;
    nhapThongTinKH(kh, ds, true);

    if (chon == 1) {
        themDauKH(ds, kh);
        cout << "=> Da them khach hang vao DAU danh sach.\n";
    } else if (chon == 2) {
        themCuoiKH(ds, kh);
        cout << "=> Da them khach hang vao CUOI danh sach.\n";
    } else {
        int maxViTri = demSoKH(ds) + 1;
        int viTri = nhapSoNguyen("  Nhap vi tri muon chen (1.." + intSangChuoi(maxViTri) + "): ", 1, maxViTri);
        if (themTaiViTriKH(ds, kh, viTri)) {
            cout << "=> Da them khach hang tai vi tri " << viTri << ".\n";
        }
    }
}

bool suaKH(DanhSachKH& ds, const string& maKH) {
    NodeKH* p = timKHTheoMa(ds, maKH);
    if (p == nullptr) {
        return false;
    }

    cout << "\nThong tin hien tai cua khach hang:\n";
    inTieuDeKH();
    inMotKH(p->data);
    cout << string(96, '-') << "\n";

    cout << "Nhap thong tin moi (giu nguyen ma " << p->data.maKH << " va tong tien da mua):\n";
    KhachHang moi = p->data;
    nhapThongTinKH(moi, ds, false);
    p->data = moi;
    return true;
}

bool xoaKH(DanhSachKH& ds, const string& maKH) {
    if (ds.head == nullptr) return false;

    // Xoá node đầu danh sách
    if (bangNhauKhongPhanBietHoaThuong(ds.head->data.maKH, maKH)) {
        NodeKH* temp = ds.head;
        ds.head = ds.head->next;
        delete temp;
        return true;
    }

    // Xoá node giữa hoặc cuối danh sách
    NodeKH* prev = ds.head;
    NodeKH* cur = ds.head->next;
    while (cur != nullptr) {
        if (bangNhauKhongPhanBietHoaThuong(cur->data.maKH, maKH)) {
            prev->next = cur->next;
            delete cur;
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

NodeKH* timKHTheoMa(const DanhSachKH& ds, const string& maKH) {
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.maKH, maKH)) {
            return p;
        }
    }
    return nullptr;
}

void timKHTheoTen(const DanhSachKH& ds, const string& tuKhoa) {
    bool timThay = false;
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        if (chuaChuoiCon(p->data.hoTen, tuKhoa)) {
            if (!timThay) {
                inTieuDeKH();
                timThay = true;
            }
            inMotKH(p->data);
        }
    }
    if (!timThay) {
        cout << "  [i] Khong tim thay khach hang nao co ten chua '" << tuKhoa << "'.\n";
    } else {
        cout << string(96, '-') << "\n";
    }
}

NodeKH* timKHTheoSDT(const DanhSachKH& ds, const string& sdt) {
    string s = xoaKhoangTrang(sdt);
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.soDienThoai == s) {
            return p;
        }
    }
    return nullptr;
}

// ============================================================
// 5. SẮP XẾP TỰ CÀI ĐẶT TRÊN DANH SÁCH LIÊN KẾT ĐƠN
// ============================================================

static void hoanDoiKH(KhachHang& a, KhachHang& b) {
    KhachHang temp = a;
    a = b;
    b = temp;
}

// Selection Sort: Sắp xếp khách hàng theo họ tên A -> Z — O(n^2)
void sapXepKHTheoTenAZ(DanhSachKH& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    for (NodeKH* i = ds.head; i->next != nullptr; i = i->next) {
        NodeKH* minNode = i;
        for (NodeKH* j = i->next; j != nullptr; j = j->next) {
            if (chuyenChuThuong(j->data.hoTen) < chuyenChuThuong(minNode->data.hoTen)) {
                minNode = j;
            }
        }
        if (minNode != i) {
            hoanDoiKH(i->data, minNode->data);
        }
    }
}

// Bubble Sort: Sắp xếp khách hàng theo tổng tiền đã mua giảm dần — O(n^2)
void sapXepKHTheoTongTienGiam(DanhSachKH& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    bool daHoanDoi;
    NodeKH* gioiHan = nullptr;
    do {
        daHoanDoi = false;
        NodeKH* p = ds.head;
        while (p->next != gioiHan) {
            if (p->data.tongTienDaMua < p->next->data.tongTienDaMua) {
                hoanDoiKH(p->data, p->next->data);
                daHoanDoi = true;
            }
            p = p->next;
        }
        gioiHan = p;
    } while (daHoanDoi);
}

// ============================================================
// 6. TÌM LỚN NHẤT / NHỎ NHẤT (MAX / MIN)
// ============================================================

void timKHMuaNhieuNhat(const DanhSachKH& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach khach hang dang rong!\n";
        return;
    }

    double maxTien = ds.head->data.tongTienDaMua;
    for (NodeKH* p = ds.head->next; p != nullptr; p = p->next) {
        if (p->data.tongTienDaMua > maxTien) {
            maxTien = p->data.tongTienDaMua;
        }
    }

    cout << "\nKhach hang MUA NHIEU TIEN NHAT (" << dinhDangTien(maxTien) << " VND):\n";
    inTieuDeKH();
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.tongTienDaMua == maxTien) {
            inMotKH(p->data);
        }
    }
    cout << string(96, '-') << "\n";
}

void timKHMuaItNhat(const DanhSachKH& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach khach hang dang rong!\n";
        return;
    }

    double minTien = ds.head->data.tongTienDaMua;
    for (NodeKH* p = ds.head->next; p != nullptr; p = p->next) {
        if (p->data.tongTienDaMua < minTien) {
            minTien = p->data.tongTienDaMua;
        }
    }

    cout << "\nKhach hang MUA IT TIEN NHAT (" << dinhDangTien(minTien) << " VND):\n";
    inTieuDeKH();
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.tongTienDaMua == minTien) {
            inMotKH(p->data);
        }
    }
    cout << string(96, '-') << "\n";
}

// ============================================================
// 7. TÍNH TỔNG / TRUNG BÌNH / ĐẾM
// ============================================================

double tinhTongChiTieuKH(const DanhSachKH& ds) {
    double tong = 0.0;
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        tong += p->data.tongTienDaMua;
    }
    return tong;
}

double tinhChiTieuTrungBinhKH(const DanhSachKH& ds) {
    int n = demSoKH(ds);
    if (n == 0) return 0.0;
    return tinhTongChiTieuKH(ds) / n;
}

// ============================================================
// 8. THỐNG KÊ THEO ĐIỀU KIỆN
// ============================================================

void thongKeKHMuaTrenX(const DanhSachKH& ds, double mucTien) {
    int dem = 0;
    for (NodeKH* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.tongTienDaMua > mucTien) {
            if (dem == 0) {
                cout << "\nDanh sach khach hang mua tren " << dinhDangTien(mucTien) << " VND:\n";
                inTieuDeKH();
            }
            inMotKH(p->data);
            dem++;
        }
    }

    if (dem == 0) {
        cout << "  [i] Khong co khach hang nao mua tren " << dinhDangTien(mucTien) << " VND.\n";
    } else {
        cout << string(96, '-') << "\n";
        cout << "Co " << dem << " khach hang thoa man dieu kien.\n";
    }
}
