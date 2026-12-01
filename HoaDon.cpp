#include "HoaDon.h"

using namespace std;

// ============================================================
// 1. KHỞI TẠO, TẠO NODE, GIẢI PHÓNG BỘ NHỚ & RÀNG BUỘC KHOÁ NGOẠI
// ============================================================

void khoiTaoDS_HD(DanhSachHD& ds) {
    ds.head = nullptr;
}

NodeHD* taoNodeHD(const HoaDon& hd) {
    NodeHD* p = new NodeHD; // Cấp phát động node mới trên Heap
    p->data = hd;
    p->next = nullptr;
    return p;
}

void giaiPhongDS_HD(DanhSachHD& ds) {
    while (ds.head != nullptr) {
        NodeHD* temp = ds.head;
        ds.head = ds.head->next;
        delete temp;
    }
}

int demSoHD(const DanhSachHD& ds) {
    int dem = 0;
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        dem++;
    }
    return dem;
}

bool kiemTraDTCoTrongHD(const DanhSachHD& dsHD, const string& maDT) {
    for (NodeHD* p = dsHD.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.maDT, maDT)) {
            return true;
        }
    }
    return false;
}

bool kiemTraKHCoTrongHD(const DanhSachHD& dsHD, const string& maKH) {
    for (NodeHD* p = dsHD.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.maKH, maKH)) {
            return true;
        }
    }
    return false;
}

// ============================================================
// 2. NHẬP - IN DANH SÁCH & ĐỌC - LƯU FILE (.txt)
// ============================================================

// Hàm phụ trợ: áp dụng tác động của hoá đơn lên tồn kho ĐT và tổng tiền KH
static void apDungHoaDon(const HoaDon& hd, DanhSachKH& dsKH, DanhSachDT& dsDT) {
    NodeDT* dt = timDTTheoMa(dsDT, hd.maDT);
    if (dt != nullptr) {
        dt->data.soLuongTon -= hd.soLuongMua;
    }
    NodeKH* kh = timKHTheoMa(dsKH, hd.maKH);
    if (kh != nullptr) {
        kh->data.tongTienDaMua += hd.thanhTien;
    }
}

// Hàm phụ trợ: hoàn trả tồn kho ĐT và trừ tổng tiền KH (dùng khi sửa/xoá hoá đơn)
static void hoanTraHoaDon(const HoaDon& hd, DanhSachKH& dsKH, DanhSachDT& dsDT) {
    NodeDT* dt = timDTTheoMa(dsDT, hd.maDT);
    if (dt != nullptr) {
        dt->data.soLuongTon += hd.soLuongMua;
    }
    NodeKH* kh = timKHTheoMa(dsKH, hd.maKH);
    if (kh != nullptr) {
        kh->data.tongTienDaMua -= hd.thanhTien;
        if (kh->data.tongTienDaMua < 0) kh->data.tongTienDaMua = 0;
    }
}

bool nhapThongTinHD(HoaDon& hd, const DanhSachHD& dsHD,
                    const DanhSachKH& dsKH, const DanhSachDT& dsDT,
                    bool kiemTraTrungMa) {
    if (dsKH.head == nullptr || dsDT.head == nullptr) {
        cout << "  [!] Can co it nhat 1 khach hang va 1 dien thoai de lap hoa don!\n";
        return false;
    }

    if (kiemTraTrungMa) {
        while (true) {
            hd.maHD = nhapChuoiKhongRong("  Nhap ma hoa don (VD: HD09, nhap 0 de huy): ");
            if (hd.maHD == "0") return false;
            if (hd.maHD.find(' ') != string::npos) {
                cout << "  [!] Ma hoa don khong duoc chua khoang trang!\n";
            } else if (timHDTheoMa(dsHD, hd.maHD) != nullptr) {
                cout << "  [!] Ma hoa don '" << hd.maHD << "' da ton tai! Vui long nhap ma khac.\n";
            } else {
                break;
            }
        }
    }

    // Kiểm tra mã khách hàng tồn tại
    NodeKH* kh = nullptr;
    while (true) {
        string maKH = nhapChuoiKhongRong("  Nhap ma khach hang (nhap 0 de huy): ");
        if (maKH == "0") return false;
        kh = timKHTheoMa(dsKH, maKH);
        if (kh == nullptr) {
            cout << "  [!] Khong tim thay khach hang co ma '" << maKH << "'!\n";
        } else {
            hd.maKH = kh->data.maKH;
            cout << "  -> Khach hang: " << kh->data.hoTen << "\n";
            break;
        }
    }

    // Kiểm tra mã điện thoại tồn tại và còn hàng trong kho
    NodeDT* dt = nullptr;
    while (true) {
        string maDT = nhapChuoiKhongRong("  Nhap ma dien thoai (nhap 0 de huy): ");
        if (maDT == "0") return false;
        dt = timDTTheoMa(dsDT, maDT);
        if (dt == nullptr) {
            cout << "  [!] Khong tim thay dien thoai co ma '" << maDT << "'!\n";
        } else if (dt->data.soLuongTon <= 0) {
            cout << "  [!] Dien thoai '" << dt->data.tenDT << "' hien da HET HANG (ton = 0)!\n";
        } else {
            hd.maDT = dt->data.maDT;
            cout << "  -> Dien thoai: " << dt->data.tenDT
                 << " | Gia: " << dinhDangTien(dt->data.giaBan)
                 << " VND | Ton kho: " << dt->data.soLuongTon << "\n";
            break;
        }
    }

    // Kiểm tra số lượng mua không vượt quá tồn kho
    hd.soLuongMua = nhapSoNguyen("  Nhap so luong mua (1.." + intSangChuoi(dt->data.soLuongTon) + "): ",
                                 1, dt->data.soLuongTon);
    nhapNgay(hd.ngayLap, "  Nhap ngay lap (dd/mm/yyyy): ");
    hd.thanhTien = hd.soLuongMua * dt->data.giaBan;

    cout << "  -> Thanh tien du kien: " << dinhDangTien(hd.thanhTien) << " VND\n";
    return true;
}

void nhapDS_HD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT) {
    if (dsKH.head == nullptr || dsDT.head == nullptr) {
        cout << "  [!] Khong the lap hoa don khi danh sach khach hang hoac dien thoai dang rong!\n";
        return;
    }

    int n = nhapSoNguyen("Nhap so luong hoa don muon lap: ", 1, 50);
    int thanhCong = 0;
    for (int i = 1; i <= n; i++) {
        cout << "\n--- Lap hoa don thu " << i << "/" << n << " ---\n";
        HoaDon hd;
        if (nhapThongTinHD(hd, dsHD, dsKH, dsDT, true)) {
            themCuoiHD(dsHD, hd);
            apDungHoaDon(hd, dsKH, dsDT); // Trừ tồn kho & cộng tổng tiền KH
            thanhCong++;
            cout << "=> Da lap hoa don '" << hd.maHD << "' va cap nhat ton kho thanh cong!\n";
        } else {
            cout << "  [i] Da huy lap hoa don thu " << i << ".\n";
        }
    }
    cout << "=> Hoan tat: da lap " << thanhCong << "/" << n << " hoa don.\n";
}

void inTieuDeHD() {
    cout << string(76, '-') << "\n";
    cout << left
         << setw(10) << "Ma HD"
         << setw(10) << "Ma KH"
         << setw(10) << "Ma DT"
         << right
         << setw(10) << "So Luong"
         << setw(16) << "Ngay Lap"
         << setw(20) << "Thanh Tien (VND)" << "\n";
    cout << string(76, '-') << "\n";
}

void inMotHD(const HoaDon& hd) {
    cout << left
         << setw(10) << hd.maHD
         << setw(10) << hd.maKH
         << setw(10) << hd.maDT
         << right
         << setw(10) << hd.soLuongMua
         << setw(16) << dinhDangNgay(hd.ngayLap)
         << setw(20) << dinhDangTien(hd.thanhTien) << "\n";
}

void inDS_HD(const DanhSachHD& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach hoa don dang rong!\n";
        return;
    }
    inTieuDeHD();
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        inMotHD(p->data);
    }
    cout << string(76, '-') << "\n";
    cout << "Tong cong: " << demSoHD(ds) << " hoa don.\n";
}

bool docFileHD(DanhSachHD& ds, const string& tenFile) {
    ifstream f(tenFile.c_str());
    if (!f.is_open()) {
        return false;
    }

    giaiPhongDS_HD(ds);

    string dong;
    while (getline(f, dong)) {
        dong = xoaKhoangTrang(dong);
        if (dong.empty()) continue;

        string truong[6];
        int soTruong = tachDongTheoDauGach(dong, truong, 6);
        if (soTruong < 6) continue;

        HoaDon hd;
        hd.maHD       = truong[0];
        hd.maKH       = truong[1];
        hd.maDT       = truong[2];
        hd.soLuongMua = chuoiSangInt(truong[3]);
        if (!tachChuoiNgay(truong[4], hd.ngayLap)) continue;
        hd.thanhTien  = chuoiSangDouble(truong[5]);

        // Khi nạp từ file chỉ đọc dữ liệu đã lưu, không trừ tồn kho lần 2
        if (timHDTheoMa(ds, hd.maHD) == nullptr) {
            themCuoiHD(ds, hd);
        }
    }

    f.close();
    return true;
}

bool luuFileHD(const DanhSachHD& ds, const string& tenFile) {
    ofstream f(tenFile.c_str());
    if (!f.is_open()) {
        return false;
    }

    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        long long tienLuu = (long long)(p->data.thanhTien + 0.5);
        f << p->data.maHD << "|"
          << p->data.maKH << "|"
          << p->data.maDT << "|"
          << p->data.soLuongMua << "|"
          << dinhDangNgay(p->data.ngayLap) << "|"
          << tienLuu << "\n";
    }

    f.close();
    return true;
}

// ============================================================
// 3. THÊM (ĐẦU / CUỐI / VỊ TRÍ BẤT KỲ), SỬA, XOÁ
// ============================================================

void themDauHD(DanhSachHD& ds, const HoaDon& hd) {
    NodeHD* p = taoNodeHD(hd);
    p->next = ds.head;
    ds.head = p;
}
void themCuoiHD(DanhSachHD& ds, const HoaDon& hd) {
    NodeHD* p = taoNodeHD(hd);
    if (ds.head == nullptr) {
        ds.head = p;
        return;
    }
    NodeHD* cur = ds.head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = p;
}

bool themTaiViTriHD(DanhSachHD& ds, const HoaDon& hd, int viTri) {
    int n = demSoHD(ds);
    if (viTri < 1 || viTri > n + 1) {
        return false;
    }
    if (viTri == 1) {
        themDauHD(ds, hd);
        return true;
    }

    NodeHD* prev = ds.head;
    for (int i = 1; i < viTri - 1; i++) {
        prev = prev->next;
    }

    NodeHD* p = taoNodeHD(hd);
    p->next = prev->next;
    prev->next = p;
    return true;
}

void themHD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT) {
    if (dsKH.head == nullptr || dsDT.head == nullptr) {
        cout << "  [!] Can co du lieu khach hang va dien thoai truoc khi lap hoa don!\n";
        return;
    }

    cout << "\n--- CHON VI TRI THEM HOA DON ---\n";
    cout << "  1. Them vao DAU danh sach\n";
    cout << "  2. Them vao CUOI danh sach\n";
    cout << "  3. Them vao VI TRI BAT KY\n";
    int chon = nhapSoNguyen("  Lua chon (1-3): ", 1, 3);

    HoaDon hd;
    if (!nhapThongTinHD(hd, dsHD, dsKH, dsDT, true)) {
        cout << "  [i] Da huy thao tac them hoa don.\n";
        return;
    }

    if (chon == 1) {
        themDauHD(dsHD, hd);
        apDungHoaDon(hd, dsKH, dsDT);
        cout << "=> Da them hoa don vao DAU danh sach va tru ton kho!\n";
    } else if (chon == 2) {
        themCuoiHD(dsHD, hd);
        apDungHoaDon(hd, dsKH, dsDT);
        cout << "=> Da them hoa don vao CUOI danh sach va tru ton kho!\n";
    } else {
        int maxViTri = demSoHD(dsHD) + 1;
        int viTri = nhapSoNguyen("  Nhap vi tri muon chen (1.." + intSangChuoi(maxViTri) + "): ", 1, maxViTri);
        if (themTaiViTriHD(dsHD, hd, viTri)) {
            apDungHoaDon(hd, dsKH, dsDT);
            cout << "=> Da them hoa don tai vi tri " << viTri << " va tru ton kho!\n";
        }
    }
}

bool suaHD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT, const string& maHD) {
    NodeHD* p = timHDTheoMa(dsHD, maHD);
    if (p == nullptr) {
        return false;
    }

    cout << "\nThong tin hien tai cua hoa don:\n";
    inTieuDeHD();
    inMotHD(p->data);
    cout << string(76, '-') << "\n";

    // Bước 1: Hoàn trả tạm thời tồn kho & tổng tiền cũ để kiểm tra chính xác tồn kho khả dụng
    HoaDon cu = p->data;
    hoanTraHoaDon(cu, dsKH, dsDT);

    cout << "Nhap thong tin moi cho hoa don " << cu.maHD << " (nhap 0 de huy):\n";
    HoaDon moi = cu;
    if (!nhapThongTinHD(moi, dsHD, dsKH, dsDT, false)) {
        // Người dùng huỷ -> khôi phục lại trạng thái cũ
        apDungHoaDon(cu, dsKH, dsDT);
        cout << "  [i] Da huy sua hoa don, giu nguyen du lieu cu.\n";
        return false;
    }

    // Bước 2: Cập nhật dữ liệu mới và trừ tồn kho / cộng tổng tiền mới
    p->data = moi;
    apDungHoaDon(moi, dsKH, dsDT);
    return true;
}

bool xoaHD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT, const string& maHD) {
    if (dsHD.head == nullptr) return false;

    // Xoá node đầu
    if (bangNhauKhongPhanBietHoaThuong(dsHD.head->data.maHD, maHD)) {
        NodeHD* temp = dsHD.head;
        hoanTraHoaDon(temp->data, dsKH, dsDT); // Hoàn trả tồn kho và trừ tổng tiền KH
        dsHD.head = dsHD.head->next;
        delete temp;
        return true;
    }

    // Xoá node giữa hoặc cuối
    NodeHD* prev = dsHD.head;
    NodeHD* cur = dsHD.head->next;
    while (cur != nullptr) {
        if (bangNhauKhongPhanBietHoaThuong(cur->data.maHD, maHD)) {
            hoanTraHoaDon(cur->data, dsKH, dsDT);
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

NodeHD* timHDTheoMa(const DanhSachHD& ds, const string& maHD) {
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.maHD, maHD)) {
            return p;
        }
    }
    return nullptr;
}

void timHDTheoNgay(const DanhSachHD& ds, const Ngay& ngayCanTim) {
    bool timThay = false;
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (soSanhNgay(p->data.ngayLap, ngayCanTim) == 0) {
            if (!timThay) {
                cout << "\nCac hoa don lap ngay " << dinhDangNgay(ngayCanTim) << ":\n";
                inTieuDeHD();
                timThay = true;
            }
            inMotHD(p->data);
        }
    }
    if (!timThay) {
        cout << "  [i] Khong co hoa don nao lap vao ngay " << dinhDangNgay(ngayCanTim) << ".\n";
    } else {
        cout << string(76, '-') << "\n";
    }
}

void timHDTheoMaKH(const DanhSachHD& ds, const string& maKH) {
    bool timThay = false;
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (bangNhauKhongPhanBietHoaThuong(p->data.maKH, maKH)) {
            if (!timThay) {
                cout << "\nLich su hoa don cua khach hang '" << maKH << "':\n";
                inTieuDeHD();
                timThay = true;
            }
            inMotHD(p->data);
        }
    }
    if (!timThay) {
        cout << "  [i] Khach hang '" << maKH << "' chua co hoa don nao.\n";
    } else {
        cout << string(76, '-') << "\n";
    }
}

// ============================================================
// 5. SẮP XẾP TỰ CÀI ĐẶT TRÊN DANH SÁCH LIÊN KẾT ĐƠN
// ============================================================

static void hoanDoiHD(HoaDon& a, HoaDon& b) {
    HoaDon temp = a;
    a = b;
    b = temp;
}

// Selection Sort: Sắp xếp hoá đơn theo thành tiền giảm dần — O(n^2)
void sapXepHDTheoThanhTienGiam(DanhSachHD& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    for (NodeHD* i = ds.head; i->next != nullptr; i = i->next) {
        NodeHD* maxNode = i;
        for (NodeHD* j = i->next; j != nullptr; j = j->next) {
            if (j->data.thanhTien > maxNode->data.thanhTien) {
                maxNode = j;
            }
        }
        if (maxNode != i) {
            hoanDoiHD(i->data, maxNode->data);
        }
    }
}

// Bubble Sort: Sắp xếp hoá đơn theo ngày lập tăng dần (cũ -> mới) — O(n^2)
void sapXepHDTheoNgayTang(DanhSachHD& ds) {
    if (ds.head == nullptr || ds.head->next == nullptr) return;

    bool daHoanDoi;
    NodeHD* gioiHan = nullptr;
    do {
        daHoanDoi = false;
        NodeHD* p = ds.head;
        while (p->next != gioiHan) {
            if (soSanhNgay(p->data.ngayLap, p->next->data.ngayLap) > 0) {
                hoanDoiHD(p->data, p->next->data);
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

void timHDThanhTienLonNhat(const DanhSachHD& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach hoa don dang rong!\n";
        return;
    }

    double maxTien = ds.head->data.thanhTien;
    for (NodeHD* p = ds.head->next; p != nullptr; p = p->next) {
        if (p->data.thanhTien > maxTien) {
            maxTien = p->data.thanhTien;
        }
    }

    cout << "\nHoa don co THANH TIEN LON NHAT (" << dinhDangTien(maxTien) << " VND):\n";
    inTieuDeHD();
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.thanhTien == maxTien) {
            inMotHD(p->data);
        }
    }
    cout << string(76, '-') << "\n";
}

void timHDThanhTienNhoNhat(const DanhSachHD& ds) {
    if (ds.head == nullptr) {
        cout << "  [i] Danh sach hoa don dang rong!\n";
        return;
    }

    double minTien = ds.head->data.thanhTien;
    for (NodeHD* p = ds.head->next; p != nullptr; p = p->next) {
        if (p->data.thanhTien < minTien) {
            minTien = p->data.thanhTien;
        }
    }

    cout << "\nHoa don co THANH TIEN NHO NHAT (" << dinhDangTien(minTien) << " VND):\n";
    inTieuDeHD();
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.thanhTien == minTien) {
            inMotHD(p->data);
        }
    }
    cout << string(76, '-') << "\n";
}

// ============================================================
// 7. TÍNH TỔNG / TRUNG BÌNH / ĐẾM
// ============================================================

double tinhTongDoanhThuHD(const DanhSachHD& ds) {
    double tong = 0.0;
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        tong += p->data.thanhTien;
    }
    return tong;
}

double tinhTrungBinhHD(const DanhSachHD& ds) {
    int n = demSoHD(ds);
    if (n == 0) return 0.0;
    return tinhTongDoanhThuHD(ds) / n;
}

int demHDTrongThang(const DanhSachHD& ds, int thang, int nam) {
    int dem = 0;
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.ngayLap.thang == thang && p->data.ngayLap.nam == nam) {
            dem++;
        }
    }
    return dem;
}

// ============================================================
// 8. THỐNG KÊ THEO ĐIỀU KIỆN
// ============================================================

void thongKeDoanhThuTheoThangNam(const DanhSachHD& ds, int thang, int nam) {
    int dem = 0;
    double tongDoanhThu = 0.0;

    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (p->data.ngayLap.thang == thang && p->data.ngayLap.nam == nam) {
            if (dem == 0) {
                cout << "\nCac hoa don trong thang " << thang << "/" << nam << ":\n";
                inTieuDeHD();
            }
            inMotHD(p->data);
            tongDoanhThu += p->data.thanhTien;
            dem++;
        }
    }

    if (dem == 0) {
        cout << "  [i] Khong co hoa don nao trong thang " << thang << "/" << nam << ".\n";
    } else {
        cout << string(76, '-') << "\n";
        cout << "So hoa don   : " << dem << "\n";
        cout << "Tong doanh thu: " << dinhDangTien(tongDoanhThu) << " VND\n";
    }
}

// Cấu trúc DSLK đơn tạm để gom nhóm số lượng bán theo từng hãng (KHÔNG dùng STL map/vector)
struct NodeThongKeHang {
    string hangSX;
    int tongSoLuongBan;
    double tongDoanhThu;
    NodeThongKeHang* next;
};

void thongKeBanTheoHang(const DanhSachHD& dsHD, const DanhSachDT& dsDT) {
    if (dsHD.head == nullptr) {
        cout << "  [i] Chua co hoa don nao de thong ke!\n";
        return;
    }

    NodeThongKeHang* headTK = nullptr;

    // Duyệt từng hoá đơn, tra cứu hãng sản xuất từ dsDT rồi cộng dồn vào DSLK tạm
    for (NodeHD* p = dsHD.head; p != nullptr; p = p->next) {
        NodeDT* dt = timDTTheoMa(dsDT, p->data.maDT);
        string hang = (dt != nullptr) ? dt->data.hangSX : "Khac";

        // Tìm xem hãng đã có trong DSLK tạm chưa
        NodeThongKeHang* tk = headTK;
        while (tk != nullptr && !bangNhauKhongPhanBietHoaThuong(tk->hangSX, hang)) {
            tk = tk->next;
        }

        if (tk != nullptr) {
            tk->tongSoLuongBan += p->data.soLuongMua;
            tk->tongDoanhThu += p->data.thanhTien;
        } else {
            // Tạo node thống kê mới và thêm vào cuối DSLK tạm
            NodeThongKeHang* moi = new NodeThongKeHang;
            moi->hangSX = hang;
            moi->tongSoLuongBan = p->data.soLuongMua;
            moi->tongDoanhThu = p->data.thanhTien;
            moi->next = nullptr;

            if (headTK == nullptr) {
                headTK = moi;
            } else {
                NodeThongKeHang* cur = headTK;
                while (cur->next != nullptr) cur = cur->next;
                cur->next = moi;
            }
        }
    }

    // In bảng thống kê theo từng hãng
    cout << "\n--- THONG KE SO LUONG BAN & DOANH THU THEO TUNG HANG ---\n";
    cout << string(56, '-') << "\n";
    cout << left  << setw(18) << "Hang San Xuat"
         << right << setw(16) << "So Luong Ban"
         << setw(22) << "Doanh Thu (VND)" << "\n";
    cout << string(56, '-') << "\n";

    int tongSL = 0;
    double tongDT = 0.0;
    for (NodeThongKeHang* tk = headTK; tk != nullptr; tk = tk->next) {
        cout << left  << setw(18) << tk->hangSX
             << right << setw(16) << tk->tongSoLuongBan
             << setw(22) << dinhDangTien(tk->tongDoanhThu) << "\n";
        tongSL += tk->tongSoLuongBan;
        tongDT += tk->tongDoanhThu;
    }
    cout << string(56, '-') << "\n";
    cout << left  << setw(18) << "TONG CONG"
         << right << setw(16) << tongSL
         << setw(22) << dinhDangTien(tongDT) << "\n";

    // Giải phóng DSLK tạm ngay sau khi dùng xong để không rò rỉ bộ nhớ
    while (headTK != nullptr) {
        NodeThongKeHang* temp = headTK;
        headTK = headTK->next;
        delete temp;
    }
}

void thongKeHDTheoKhoangNgay(const DanhSachHD& ds, const Ngay& tuNgay, const Ngay& denNgay) {
    Ngay a = tuNgay;
    Ngay b = denNgay;
    if (soSanhNgay(a, b) > 0) {
        Ngay temp = a;
        a = b;
        b = temp;
    }

    int dem = 0;
    double tongTien = 0.0;
    for (NodeHD* p = ds.head; p != nullptr; p = p->next) {
        if (soSanhNgay(p->data.ngayLap, a) >= 0 && soSanhNgay(p->data.ngayLap, b) <= 0) {
            if (dem == 0) {
                cout << "\nCac hoa don tu ngay " << dinhDangNgay(a)
                     << " den ngay " << dinhDangNgay(b) << ":\n";
                inTieuDeHD();
            }
            inMotHD(p->data);
            tongTien += p->data.thanhTien;
            dem++;
        }
    }

    if (dem == 0) {
        cout << "  [i] Khong co hoa don nao trong khoang thoi gian nay.\n";
    } else {
        cout << string(76, '-') << "\n";
        cout << "So hoa don   : " << dem << "\n";
        cout << "Tong doanh thu: " << dinhDangTien(tongTien) << " VND\n";
    }
}
