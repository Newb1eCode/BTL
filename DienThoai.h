#ifndef DIEN_THOAI_H
#define DIEN_THOAI_H

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "TienIch.h"

// Cấu trúc dữ liệu cho 1 điện thoại
struct DienThoai {
    std::string maDT;
    std::string tenDT;
    std::string hangSX;
    int ram;            // Đơn vị: GB
    int boNho;          // Đơn vị: GB
    double giaBan;      // Đơn vị: VNĐ
    int soLuongTon;
    int namSX;
};

// Node của danh sách liên kết đơn quản lý điện thoại
struct NodeDT {
    DienThoai data;
    NodeDT* next;
};

// Danh sách liên kết đơn chỉ quản lý con trỏ đầu (head)
struct DanhSachDT {
    NodeDT* head;
};

// 1. Khởi tạo, tạo node, giải phóng bộ nhớ & đếm phần tử
void khoiTaoDS_DT(DanhSachDT& ds);
NodeDT* taoNodeDT(const DienThoai& dt);
void giaiPhongDS_DT(DanhSachDT& ds);
int demSoDT(const DanhSachDT& ds);

// 2. Nhập - In danh sách & Đọc - Lưu file văn bản (.txt)
void nhapThongTinDT(DienThoai& dt, const DanhSachDT& ds, bool kiemTraTrungMa);
void nhapDS_DT(DanhSachDT& ds);
void inTieuDeDT();
void inMotDT(const DienThoai& dt);
void inDS_DT(const DanhSachDT& ds);
bool docFileDT(DanhSachDT& ds, const std::string& tenFile);
bool luuFileDT(const DanhSachDT& ds, const std::string& tenFile);

// 3. Thêm (đầu / cuối / vị trí bất kỳ), Sửa theo mã, Xoá theo mã
void themDauDT(DanhSachDT& ds, const DienThoai& dt);
void themCuoiDT(DanhSachDT& ds, const DienThoai& dt);
bool themTaiViTriDT(DanhSachDT& ds, const DienThoai& dt, int viTri);
void themDT(DanhSachDT& ds);
bool suaDT(DanhSachDT& ds, const std::string& maDT);
bool xoaDT(DanhSachDT& ds, const std::string& maDT);

// 4. Tìm kiếm
NodeDT* timDTTheoMa(const DanhSachDT& ds, const std::string& maDT);
void timDTTheoHang(const DanhSachDT& ds, const std::string& hangSX);
void timDTTheoTen(const DanhSachDT& ds, const std::string& tuKhoa);

// 5. Sắp xếp tự cài đặt (Selection Sort & Bubble Sort trên DSLK đơn)
void sapXepDTTheoGiaTang(DanhSachDT& ds);
void sapXepDTTheoTenAZ(DanhSachDT& ds);
void sapXepDTTheoTonGiam(DanhSachDT& ds);

// 6. Tìm lớn nhất / nhỏ nhất (Max / Min)
void timDTGiaCaoNhat(const DanhSachDT& ds);
void timDTGiaThapNhat(const DanhSachDT& ds);

// 7. Tính tổng / trung bình / đếm
int tinhTongTonKhoDT(const DanhSachDT& ds);
double tinhGiaTrungBinhDT(const DanhSachDT& ds);
int demDTTheoHang(const DanhSachDT& ds, const std::string& hangSX);

// 8. Thống kê theo điều kiện
void thongKeDTTheoKhoangGia(const DanhSachDT& ds, double giaMin, double giaMax);
void thongKeDTSapHetHang(const DanhSachDT& ds, int nguongTon);

#endif
