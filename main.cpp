#include <iostream>
#include <string>
#include "TienIch.h"
#include "DienThoai.h"
#include "KhachHang.h"
#include "HoaDon.h"

using namespace std;

const string FILE_DT = "DienThoai.txt";
const string FILE_KH = "KhachHang.txt";
const string FILE_HD = "HoaDon.txt";

// ============================================================
// MENU CON 1: QUẢN LÝ ĐIỆN THOẠI (MODULE THÀNH VIÊN 1)
// ============================================================
void menuDienThoai(DanhSachDT& dsDT, const DanhSachHD& dsHD) {
    while (true) {
        cout << "\n================= QUAN LY DIEN THOAI =================\n";
        cout << "  1. In danh sach dien thoai\n";
        cout << "  2. Nhap them nhieu dien thoai\n";
        cout << "  3. Them 1 dien thoai (dau / cuoi / vi tri bat ky)\n";
        cout << "  4. Sua thong tin dien thoai theo ma\n";
        cout << "  5. Xoa dien thoai theo ma\n";
        cout << "  6. Tim kiem dien thoai (theo ma / hang / ten)\n";
        cout << "  7. Sap xep dien thoai (gia tang / ten A-Z / ton giam)\n";
        cout << "  8. Tim dien thoai gia CAO NHAT / THAP NHAT\n";
        cout << "  9. Tong ton kho / Gia trung binh / Dem theo hang\n";
        cout << " 10. Thong ke theo khoang gia [a, b]\n";
        cout << " 11. Thong ke dien thoai sap het hang (ton < 5)\n";
        cout << " 12. Luu danh sach dien thoai ra file\n";
        cout << "  0. Quay lai menu chinh\n";
        cout << "======================================================\n";

        int chon = nhapSoNguyen("Chon chuc nang (0-12): ", 0, 12);
        if (chon == 0) break;

        switch (chon) {
            case 1:
                inDS_DT(dsDT);
                break;
            case 2:
                nhapDS_DT(dsDT);
                break;
            case 3:
                themDT(dsDT);
                break;
            case 4: {
                string ma = nhapChuoiKhongRong("Nhap ma dien thoai can sua: ");
                if (suaDT(dsDT, ma)) {
                    cout << "=> Cap nhat thong tin dien thoai thanh cong!\n";
                } else {
                    cout << "  [!] Khong tim thay dien thoai co ma '" << ma << "'.\n";
                }
                break;
            }
            case 5: {
                string ma = nhapChuoiKhongRong("Nhap ma dien thoai can xoa: ");
                if (kiemTraDTCoTrongHD(dsHD, ma)) {
                    cout << "  [!] Khong the xoa! Dien thoai '" << ma << "' da phat sinh trong hoa don.\n";
                } else if (xoaDT(dsDT, ma)) {
                    cout << "=> Da xoa dien thoai '" << ma << "' thanh cong!\n";
                } else {
                    cout << "  [!] Khong tim thay dien thoai co ma '" << ma << "'.\n";
                }
                break;
            }
            case 6: {
                cout << "  1. Tim theo ma | 2. Tim theo hang SX | 3. Tim theo ten\n";
                int kieu = nhapSoNguyen("  Chon kieu tim (1-3): ", 1, 3);
                if (kieu == 1) {
                    string ma = nhapChuoiKhongRong("  Nhap ma dien thoai: ");
                    NodeDT* kq = timDTTheoMa(dsDT, ma);
                    if (kq == nullptr) {
                        cout << "  [i] Khong tim thay dien thoai co ma '" << ma << "'.\n";
                    } else {
                        inTieuDeDT();
                        inMotDT(kq->data);
                        cout << string(106, '-') << "\n";
                    }
                } else if (kieu == 2) {
                    string hang = nhapChuoiKhongRong("  Nhap ten hang san xuat: ");
                    timDTTheoHang(dsDT, hang);
                } else {
                    string ten = nhapChuoiKhongRong("  Nhap tu khoa ten dien thoai: ");
                    timDTTheoTen(dsDT, ten);
                }
                break;
            }
            case 7: {
                cout << "  1. Gia ban tang dan | 2. Ten A-Z | 3. So luong ton giam dan\n";
                int kieu = nhapSoNguyen("  Chon tieu chi sap xep (1-3): ", 1, 3);
                if (kieu == 1) sapXepDTTheoGiaTang(dsDT);
                else if (kieu == 2) sapXepDTTheoTenAZ(dsDT);
                else sapXepDTTheoTonGiam(dsDT);
                cout << "=> Da sap xep xong!\n";
                inDS_DT(dsDT);
                break;
            }
            case 8:
                timDTGiaCaoNhat(dsDT);
                timDTGiaThapNhat(dsDT);
                break;
            case 9: {
                cout << "\n--- TONG / TRUNG BINH / DEM (DIEN THOAI) ---\n";
                cout << "  Tong so mau dien thoai : " << demSoDT(dsDT) << "\n";
                cout << "  Tong so luong ton kho  : " << tinhTongTonKhoDT(dsDT) << " chiec\n";
                cout << "  Gia ban trung binh     : " << dinhDangTien(tinhGiaTrungBinhDT(dsDT)) << " VND\n";
                string hang = nhapChuoiKhongRong("  Nhap ten hang muon dem so mau (VD: Apple): ");
                cout << "  -> Hang '" << hang << "' co " << demDTTheoHang(dsDT, hang) << " mau dien thoai.\n";
                break;
            }
            case 10: {
                double a = nhapSoThuc("Nhap gia thap nhat (VND): ", 0);
                double b = nhapSoThuc("Nhap gia cao nhat (VND): ", 0);
                thongKeDTTheoKhoangGia(dsDT, a, b);
                break;
            }
            case 11:
                thongKeDTSapHetHang(dsDT, 5);
                break;
            case 12:
                if (luuFileDT(dsDT, FILE_DT)) {
                    cout << "=> Da luu danh sach dien thoai vao file '" << FILE_DT << "'.\n";
                } else {
                    cout << "  [!] Loi ghi file '" << FILE_DT << "'!\n";
                }
                break;
        }
    }
}

// ============================================================
// MENU CON 2: QUẢN LÝ KHÁCH HÀNG (MODULE THÀNH VIÊN 2)
// ============================================================
void menuKhachHang(DanhSachKH& dsKH, const DanhSachHD& dsHD) {
    while (true) {
        cout << "\n================= QUAN LY KHACH HANG =================\n";
        cout << "  1. In danh sach khach hang\n";
        cout << "  2. Nhap them nhieu khach hang\n";
        cout << "  3. Them 1 khach hang (dau / cuoi / vi tri bat ky)\n";
        cout << "  4. Sua thong tin khach hang theo ma\n";
        cout << "  5. Xoa khach hang theo ma\n";
        cout << "  6. Tim kiem khach hang (theo ma / ten / SDT)\n";
        cout << "  7. Sap xep khach hang (ten A-Z / tong tien giam)\n";
        cout << "  8. Tim khach hang mua NHIEU NHAT / IT NHAT\n";
        cout << "  9. Dem so KH / Tong & Trung binh chi tieu\n";
        cout << " 10. Thong ke khach hang mua tren X trieu VND\n";
        cout << " 11. Luu danh sach khach hang ra file\n";
        cout << "  0. Quay lai menu chinh\n";
        cout << "======================================================\n";

        int chon = nhapSoNguyen("Chon chuc nang (0-11): ", 0, 11);
        if (chon == 0) break;

        switch (chon) {
            case 1:
                inDS_KH(dsKH);
                break;
            case 2:
                nhapDS_KH(dsKH);
                break;
            case 3:
                themKH(dsKH);
                break;
            case 4: {
                string ma = nhapChuoiKhongRong("Nhap ma khach hang can sua: ");
                if (suaKH(dsKH, ma)) {
                    cout << "=> Cap nhat thong tin khach hang thanh cong!\n";
                } else {
                    cout << "  [!] Khong tim thay khach hang co ma '" << ma << "'.\n";
                }
                break;
            }
            case 5: {
                string ma = nhapChuoiKhongRong("Nhap ma khach hang can xoa: ");
                if (kiemTraKHCoTrongHD(dsHD, ma)) {
                    cout << "  [!] Khong the xoa! Khach hang '" << ma << "' da co hoa don trong he thong.\n";
                } else if (xoaKH(dsKH, ma)) {
                    cout << "=> Da xoa khach hang '" << ma << "' thanh cong!\n";
                } else {
                    cout << "  [!] Khong tim thay khach hang co ma '" << ma << "'.\n";
                }
                break;
            }
            case 6: {
                cout << "  1. Tim theo ma | 2. Tim theo ten | 3. Tim theo SDT\n";
                int kieu = nhapSoNguyen("  Chon kieu tim (1-3): ", 1, 3);
                if (kieu == 1) {
                    string ma = nhapChuoiKhongRong("  Nhap ma khach hang: ");
                    NodeKH* kq = timKHTheoMa(dsKH, ma);
                    if (kq == nullptr) {
                        cout << "  [i] Khong tim thay khach hang co ma '" << ma << "'.\n";
                    } else {
                        inTieuDeKH();
                        inMotKH(kq->data);
                        cout << string(96, '-') << "\n";
                    }
                } else if (kieu == 2) {
                    string ten = nhapChuoiKhongRong("  Nhap tu khoa ten khach hang: ");
                    timKHTheoTen(dsKH, ten);
                } else {
                    string sdt = nhapChuoiKhongRong("  Nhap so dien thoai can tim: ");
                    NodeKH* kq = timKHTheoSDT(dsKH, sdt);
                    if (kq == nullptr) {
                        cout << "  [i] Khong tim thay khach hang co SDT '" << sdt << "'.\n";
                    } else {
                        inTieuDeKH();
                        inMotKH(kq->data);
                        cout << string(96, '-') << "\n";
                    }
                }
                break;
            }
            case 7: {
                cout << "  1. Ho ten A-Z | 2. Tong tien da mua giam dan\n";
                int kieu = nhapSoNguyen("  Chon tieu chi sap xep (1-2): ", 1, 2);
                if (kieu == 1) sapXepKHTheoTenAZ(dsKH);
                else sapXepKHTheoTongTienGiam(dsKH);
                cout << "=> Da sap xep xong!\n";
                inDS_KH(dsKH);
                break;
            }
            case 8:
                timKHMuaNhieuNhat(dsKH);
                timKHMuaItNhat(dsKH);
                break;
            case 9:
                cout << "\n--- TONG / TRUNG BINH / DEM (KHACH HANG) ---\n";
                cout << "  Tong so khach hang      : " << demSoKH(dsKH) << "\n";
                cout << "  Tong chi tieu toan bo KH: " << dinhDangTien(tinhTongChiTieuKH(dsKH)) << " VND\n";
                cout << "  Chi tieu trung binh / KH: " << dinhDangTien(tinhChiTieuTrungBinhKH(dsKH)) << " VND\n";
                break;
            case 10: {
                double xTrieu = nhapSoThuc("Nhap moc chi tieu X (trieu VND, VD: 20): ", 0);
                thongKeKHMuaTrenX(dsKH, xTrieu * 1000000.0);
                break;
            }
            case 11:
                if (luuFileKH(dsKH, FILE_KH)) {
                    cout << "=> Da luu danh sach khach hang vao file '" << FILE_KH << "'.\n";
                } else {
                    cout << "  [!] Loi ghi file '" << FILE_KH << "'!\n";
                }
                break;
        }
    }
}

// ============================================================
// MENU CON 3: QUẢN LÝ HOÁ ĐƠN & THỐNG KÊ TỔNG HỢP (THÀNH VIÊN 3)
// ============================================================
void menuHoaDon(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT) {
    while (true) {
        cout << "\n========== QUAN LY HOA DON & THONG KE ==========\n";
        cout << "  1. In danh sach hoa don\n";
        cout << "  2. Lap nhieu hoa don moi\n";
        cout << "  3. Them 1 hoa don (dau / cuoi / vi tri bat ky)\n";
        cout << "  4. Sua hoa don theo ma\n";
        cout << "  5. Xoa hoa don theo ma (hoan tra ton kho)\n";
        cout << "  6. Tim kiem hoa don (theo ma / ngay / ma KH)\n";
        cout << "  7. Sap xep hoa don (thanh tien giam / ngay tang)\n";
        cout << "  8. Tim hoa don thanh tien LON NHAT / NHO NHAT\n";
        cout << "  9. Tong doanh thu / Trung binh HD / Dem HD trong thang\n";
        cout << " 10. Thong ke doanh thu theo thang/nam\n";
        cout << " 11. Thong ke so luong ban & doanh thu theo tung hang\n";
        cout << " 12. Thong ke hoa don theo khoang ngay [tu ngay - den ngay]\n";
        cout << " 13. Luu danh sach hoa don ra file\n";
        cout << "  0. Quay lai menu chinh\n";
        cout << "================================================\n";

        int chon = nhapSoNguyen("Chon chuc nang (0-13): ", 0, 13);
        if (chon == 0) break;

        switch (chon) {
            case 1:
                inDS_HD(dsHD);
                break;
            case 2:
                nhapDS_HD(dsHD, dsKH, dsDT);
                break;
            case 3:
                themHD(dsHD, dsKH, dsDT);
                break;
            case 4: {
                string ma = nhapChuoiKhongRong("Nhap ma hoa don can sua: ");
                if (suaHD(dsHD, dsKH, dsDT, ma)) {
                    cout << "=> Da sua hoa don va dong bo ton kho thanh cong!\n";
                } else if (timHDTheoMa(dsHD, ma) == nullptr) {
                    cout << "  [!] Khong tim thay hoa don co ma '" << ma << "'.\n";
                }
                break;
            }
            case 5: {
                string ma = nhapChuoiKhongRong("Nhap ma hoa don can xoa: ");
                if (xoaHD(dsHD, dsKH, dsDT, ma)) {
                    cout << "=> Da xoa hoa don '" << ma << "' va hoan tra ton kho!\n";
                } else {
                    cout << "  [!] Khong tim thay hoa don co ma '" << ma << "'.\n";
                }
                break;
            }
            case 6: {
                cout << "  1. Tim theo ma HD | 2. Tim theo ngay lap | 3. Tim theo ma KH\n";
                int kieu = nhapSoNguyen("  Chon kieu tim (1-3): ", 1, 3);
                if (kieu == 1) {
                    string ma = nhapChuoiKhongRong("  Nhap ma hoa don: ");
                    NodeHD* kq = timHDTheoMa(dsHD, ma);
                    if (kq == nullptr) {
                        cout << "  [i] Khong tim thay hoa don co ma '" << ma << "'.\n";
                    } else {
                        inTieuDeHD();
                        inMotHD(kq->data);
                        cout << string(76, '-') << "\n";
                    }
                } else if (kieu == 2) {
                    Ngay d;
                    nhapNgay(d, "  Nhap ngay lap can tim (dd/mm/yyyy): ");
                    timHDTheoNgay(dsHD, d);
                } else {
                    string maKH = nhapChuoiKhongRong("  Nhap ma khach hang: ");
                    timHDTheoMaKH(dsHD, maKH);
                }
                break;
            }
            case 7: {
                cout << "  1. Thanh tien giam dan | 2. Ngay lap tang dan\n";
                int kieu = nhapSoNguyen("  Chon tieu chi sap xep (1-2): ", 1, 2);
                if (kieu == 1) sapXepHDTheoThanhTienGiam(dsHD);
                else sapXepHDTheoNgayTang(dsHD);
                cout << "=> Da sap xep xong!\n";
                inDS_HD(dsHD);
                break;
            }
            case 8:
                timHDThanhTienLonNhat(dsHD);
                timHDThanhTienNhoNhat(dsHD);
                break;
            case 9: {
                cout << "\n--- TONG / TRUNG BINH / DEM (HOA DON) ---\n";
                cout << "  Tong so hoa don        : " << demSoHD(dsHD) << "\n";
                cout << "  Tong doanh thu         : " << dinhDangTien(tinhTongDoanhThuHD(dsHD)) << " VND\n";
                cout << "  Gia tri trung binh / HD: " << dinhDangTien(tinhTrungBinhHD(dsHD)) << " VND\n";
                int thang = nhapSoNguyen("  Nhap thang muon dem so HD (1-12): ", 1, 12);
                int nam = nhapSoNguyen("  Nhap nam (2000-2100): ", 2000, 2100);
                cout << "  -> Thang " << thang << "/" << nam << " co "
                     << demHDTrongThang(dsHD, thang, nam) << " hoa don.\n";
                break;
            }
            case 10: {
                int thang = nhapSoNguyen("Nhap thang can thong ke (1-12): ", 1, 12);
                int nam = nhapSoNguyen("Nhap nam (2000-2100): ", 2000, 2100);
                thongKeDoanhThuTheoThangNam(dsHD, thang, nam);
                break;
            }
            case 11:
                thongKeBanTheoHang(dsHD, dsDT);
                break;
            case 12: {
                Ngay tuNgay, denNgay;
                nhapNgay(tuNgay, "Nhap tu ngay (dd/mm/yyyy): ");
                nhapNgay(denNgay, "Nhap den ngay (dd/mm/yyyy): ");
                thongKeHDTheoKhoangNgay(dsHD, tuNgay, denNgay);
                break;
            }
            case 13:
                if (luuFileHD(dsHD, FILE_HD)) {
                    cout << "=> Da luu danh sach hoa don vao file '" << FILE_HD << "'.\n";
                } else {
                    cout << "  [!] Loi ghi file '" << FILE_HD << "'!\n";
                }
                break;
        }
    }
}

// ============================================================
// HÀM PHỤ TRỢ NẠP / LƯU TOÀN BỘ 3 FILE
// ============================================================
void napTatCaFile(DanhSachDT& dsDT, DanhSachKH& dsKH, DanhSachHD& dsHD) {
    cout << "\n--- DANG NAP DU LIEU TU FILE ---\n";
    if (docFileDT(dsDT, FILE_DT))
        cout << "  [OK] Da nap " << demSoDT(dsDT) << " dien thoai tu '" << FILE_DT << "'.\n";
    else
        cout << "  [!] Chua co file '" << FILE_DT << "' (khoi tao danh sach rong).\n";

    if (docFileKH(dsKH, FILE_KH))
        cout << "  [OK] Da nap " << demSoKH(dsKH) << " khach hang tu '" << FILE_KH << "'.\n";
    else
        cout << "  [!] Chua co file '" << FILE_KH << "' (khoi tao danh sach rong).\n";

    if (docFileHD(dsHD, FILE_HD))
        cout << "  [OK] Da nap " << demSoHD(dsHD) << " hoa don tu '" << FILE_HD << "'.\n";
    else
        cout << "  [!] Chua co file '" << FILE_HD << "' (khoi tao danh sach rong).\n";
}

void luuTatCaFile(const DanhSachDT& dsDT, const DanhSachKH& dsKH, const DanhSachHD& dsHD) {
    bool okDT = luuFileDT(dsDT, FILE_DT);
    bool okKH = luuFileKH(dsKH, FILE_KH);
    bool okHD = luuFileHD(dsHD, FILE_HD);

    if (okDT && okKH && okHD) {
        cout << "=> Da luu thanh cong ca 3 file: " << FILE_DT << ", " << FILE_KH << ", " << FILE_HD << ".\n";
    } else {
        cout << "  [!] Co loi khi luu mot trong cac file du lieu!\n";
    }
}

// ============================================================
// HÀM MAIN: KHỞI TẠO -> NẠP FILE -> MENU LẶP -> GIẢI PHÓNG BỘ NHỚ
// ============================================================
int main() {
    DanhSachDT dsDT;
    DanhSachKH dsKH;
    DanhSachHD dsHD;

    // 1. Khởi tạo 3 danh sách liên kết đơn rỗng
    khoiTaoDS_DT(dsDT);
    khoiTaoDS_KH(dsKH);
    khoiTaoDS_HD(dsHD);

    // 2. Tự động nạp dữ liệu từ 3 file .txt khi khởi động
    cout << "======================================================\n";
    cout << "   CHUONG TRINH QUAN LY BAN DIEN THOAI DI DONG (C++)\n";
    cout << "        Cau truc du lieu: Danh sach lien ket don      \n";
    cout << "======================================================\n";
    napTatCaFile(dsDT, dsKH, dsHD);

    // 3. Menu tổng lặp đến khi người dùng chọn thoát (0)
    while (true) {
        cout << "\n==================== MENU CHINH ======================\n";
        cout << "  1. Quan ly Dien thoai    (Hien co: " << demSoDT(dsDT) << " mau)\n";
        cout << "  2. Quan ly Khach hang    (Hien co: " << demSoKH(dsKH) << " KH)\n";
        cout << "  3. Quan ly Hoa don & Thong ke (Hien co: " << demSoHD(dsHD) << " HD)\n";
        cout << "  4. Luu toan bo du lieu ra 3 file (.txt)\n";
        cout << "  5. Nap lai du lieu tu 3 file (.txt)\n";
        cout << "  0. Thoat chuong trinh\n";
        cout << "======================================================\n";

        int chon = nhapSoNguyen("Chon chuc nang (0-5): ", 0, 5);

        if (chon == 0) {
            int luu = nhapSoNguyen("Ban co muon luu du lieu truoc khi thoat? (1: Co, 0: Khong): ", 0, 1);
            if (luu == 1) {
                luuTatCaFile(dsDT, dsKH, dsHD);
            }
            break;
        }

        switch (chon) {
            case 1:
                menuDienThoai(dsDT, dsHD);
                break;
            case 2:
                menuKhachHang(dsKH, dsHD);
                break;
            case 3:
                menuHoaDon(dsHD, dsKH, dsDT);
                break;
            case 4:
                luuTatCaFile(dsDT, dsKH, dsHD);
                break;
            case 5:
                napTatCaFile(dsDT, dsKH, dsHD);
                break;
        }
    }

    // 4. Giải phóng toàn bộ bộ nhớ động của 3 DSLK đơn trước khi thoát
    giaiPhongDS_HD(dsHD);
    giaiPhongDS_KH(dsKH);
    giaiPhongDS_DT(dsDT);

    cout << "\nDa giai phong bo nho va thoat chuong trinh. Hen gap lai!\n";
    return 0;
}
