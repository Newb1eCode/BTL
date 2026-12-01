#ifndef HOA_DON_H
#define HOA_DON_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "TienIch.h"
#include "DienThoai.h"
#include "KhachHang.h"

// Cấu trúc dữ liệu cho 1 hoá đơn bán hàng
struct HoaDon {
    std::string maHD;
    std::string maKH;   // Khoá ngoại tham chiếu KhachHang.maKH
    std::string maDT;   // Khoá ngoại tham chiếu DienThoai.maDT
    int soLuongMua;
    Ngay ngayLap;
    double thanhTien;   // Tự tính = soLuongMua * DienThoai.giaBan
};

// Node của danh sách liên kết đơn quản lý hoá đơn
struct NodeHD {
    HoaDon data;
    NodeHD* next;
};

// Danh sách liên kết đơn quản lý hoá đơn (chỉ dùng con trỏ head)
struct DanhSachHD {
    NodeHD* head;
};

// 1. Khởi tạo, tạo node, giải phóng bộ nhớ & kiểm tra ràng buộc khoá ngoại
void khoiTaoDS_HD(DanhSachHD& ds);
NodeHD* taoNodeHD(const HoaDon& hd);
void giaiPhongDS_HD(DanhSachHD& ds);
int demSoHD(const DanhSachHD& ds);
bool kiemTraDTCoTrongHD(const DanhSachHD& dsHD, const std::string& maDT);
bool kiemTraKHCoTrongHD(const DanhSachHD& dsHD, const std::string& maKH);

// 2. Nhập - In danh sách & Đọc - Lưu file văn bản (.txt)
bool nhapThongTinHD(HoaDon& hd, const DanhSachHD& dsHD,
                    const DanhSachKH& dsKH, const DanhSachDT& dsDT,
                    bool kiemTraTrungMa);
void nhapDS_HD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT);
void inTieuDeHD();
void inMotHD(const HoaDon& hd);
void inDS_HD(const DanhSachHD& ds);
bool docFileHD(DanhSachHD& ds, const std::string& tenFile);
bool luuFileHD(const DanhSachHD& ds, const std::string& tenFile);

// 3. Thêm (đầu / cuối / vị trí bất kỳ - kiểm tra & trừ tồn kho), Sửa, Xoá
void themDauHD(DanhSachHD& ds, const HoaDon& hd);
void themCuoiHD(DanhSachHD& ds, const HoaDon& hd);
bool themTaiViTriHD(DanhSachHD& ds, const HoaDon& hd, int viTri);
void themHD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT);
bool suaHD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT, const std::string& maHD);
bool xoaHD(DanhSachHD& dsHD, DanhSachKH& dsKH, DanhSachDT& dsDT, const std::string& maHD);

// 4. Tìm kiếm
NodeHD* timHDTheoMa(const DanhSachHD& ds, const std::string& maHD);
void timHDTheoNgay(const DanhSachHD& ds, const Ngay& ngayCanTim);
void timHDTheoMaKH(const DanhSachHD& ds, const std::string& maKH);

// 5. Sắp xếp tự cài đặt (Selection Sort & Bubble Sort trên DSLK đơn)
void sapXepHDTheoThanhTienGiam(DanhSachHD& ds);
void sapXepHDTheoNgayTang(DanhSachHD& ds);

// 6. Tìm lớn nhất / nhỏ nhất (Max / Min)
void timHDThanhTienLonNhat(const DanhSachHD& ds);
void timHDThanhTienNhoNhat(const DanhSachHD& ds);

// 7. Tính tổng / trung bình / đếm
double tinhTongDoanhThuHD(const DanhSachHD& ds);
double tinhTrungBinhHD(const DanhSachHD& ds);
int demHDTrongThang(const DanhSachHD& ds, int thang, int nam);

// 8. Thống kê theo điều kiện
void thongKeDoanhThuTheoThangNam(const DanhSachHD& ds, int thang, int nam);
void thongKeBanTheoHang(const DanhSachHD& dsHD, const DanhSachDT& dsDT);
void thongKeHDTheoKhoangNgay(const DanhSachHD& ds, const Ngay& tuNgay, const Ngay& denNgay);

#endif
