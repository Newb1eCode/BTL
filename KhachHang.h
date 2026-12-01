#ifndef KHACH_HANG_H
#define KHACH_HANG_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "TienIch.h"

// Cấu trúc dữ liệu cho 1 khách hàng
struct KhachHang {
    std::string maKH;
    std::string hoTen;
    std::string soDienThoai;
    std::string diaChi;
    double tongTienDaMua; // Đơn vị: VNĐ (tự cập nhật khi lập/sửa/xoá hoá đơn)
};

// Node của danh sách liên kết đơn quản lý khách hàng
struct NodeKH {
    KhachHang data;
    NodeKH* next;
};

// Danh sách liên kết đơn quản lý khách hàng (chỉ dùng con trỏ head)
struct DanhSachKH {
    NodeKH* head;
};

// 1. Khởi tạo, tạo node, giải phóng bộ nhớ & đếm phần tử
void khoiTaoDS_KH(DanhSachKH& ds);
NodeKH* taoNodeKH(const KhachHang& kh);
void giaiPhongDS_KH(DanhSachKH& ds);
int demSoKH(const DanhSachKH& ds);

// 2. Nhập - In danh sách & Đọc - Lưu file văn bản (.txt)
void nhapThongTinKH(KhachHang& kh, const DanhSachKH& ds, bool kiemTraTrungMa);
void nhapDS_KH(DanhSachKH& ds);
void inTieuDeKH();
void inMotKH(const KhachHang& kh);
void inDS_KH(const DanhSachKH& ds);
bool docFileKH(DanhSachKH& ds, const std::string& tenFile);
bool luuFileKH(const DanhSachKH& ds, const std::string& tenFile);

// 3. Thêm (đầu / cuối / vị trí bất kỳ), Sửa theo mã, Xoá theo mã
void themDauKH(DanhSachKH& ds, const KhachHang& kh);
void themCuoiKH(DanhSachKH& ds, const KhachHang& kh);
bool themTaiViTriKH(DanhSachKH& ds, const KhachHang& kh, int viTri);
void themKH(DanhSachKH& ds);
bool suaKH(DanhSachKH& ds, const std::string& maKH);
bool xoaKH(DanhSachKH& ds, const std::string& maKH);

// 4. Tìm kiếm
NodeKH* timKHTheoMa(const DanhSachKH& ds, const std::string& maKH);
void timKHTheoTen(const DanhSachKH& ds, const std::string& tuKhoa);
NodeKH* timKHTheoSDT(const DanhSachKH& ds, const std::string& sdt);

// 5. Sắp xếp tự cài đặt (Selection Sort & Bubble Sort trên DSLK đơn)
void sapXepKHTheoTenAZ(DanhSachKH& ds);
void sapXepKHTheoTongTienGiam(DanhSachKH& ds);

// 6. Tìm lớn nhất / nhỏ nhất (Max / Min)
void timKHMuaNhieuNhat(const DanhSachKH& ds);
void timKHMuaItNhat(const DanhSachKH& ds);

// 7. Tính tổng / trung bình / đếm
double tinhTongChiTieuKH(const DanhSachKH& ds);
double tinhChiTieuTrungBinhKH(const DanhSachKH& ds);

// 8. Thống kê theo điều kiện
void thongKeKHMuaTrenX(const DanhSachKH& ds, double mucTien);

#endif
