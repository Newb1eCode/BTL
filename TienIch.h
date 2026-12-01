#ifndef TIEN_ICH_H
#define TIEN_ICH_H

#include <iostream>
#include <string>
#include <cstring>

// Cấu trúc lưu trữ ngày/tháng/năm
struct Ngay {
    int ngay;
    int thang;
    int nam;
};

// Xoá khoảng trắng, tab, ký tự xuống dòng thừa ở đầu và cuối chuỗi
inline std::string xoaKhoangTrang(const std::string& s) {
    int start = 0;
    int end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) {
        end--;
    }
    if (start > end) return "";
    return s.substr(start, end - start + 1);
}

// Chuyển toàn bộ chữ hoa ASCII sang chữ thường (không cần <cctype>)
inline std::string chuyenChuThuong(const std::string& s) {
    std::string kq = s;
    for (int i = 0; i < (int)kq.length(); i++) {
        if (kq[i] >= 'A' && kq[i] <= 'Z') {
            kq[i] = kq[i] + ('a' - 'A');
        }
    }
    return kq;
}

// Kiểm tra chuoiGoc có chứa tuKhoa hay không (không phân biệt hoa/thường)
inline bool chuaChuoiCon(const std::string& chuoiGoc, const std::string& tuKhoa) {
    std::string a = chuyenChuThuong(chuoiGoc);
    std::string b = chuyenChuThuong(tuKhoa);
    return a.find(b) != std::string::npos;
}

// So sánh 2 chuỗi không phân biệt hoa/thường (dùng cho mã và tên)
inline bool bangNhauKhongPhanBietHoaThuong(const std::string& a, const std::string& b) {
    return chuyenChuThuong(xoaKhoangTrang(a)) == chuyenChuThuong(xoaKhoangTrang(b));
}

// Kiểm tra chuỗi có phải số nguyên hợp lệ không
inline bool laSoNguyenHopLe(const std::string& s) {
    std::string t = xoaKhoangTrang(s);
    if (t.empty()) return false;
    int i = 0;
    if (t[0] == '-' || t[0] == '+') {
        if (t.length() == 1) return false;
        i = 1;
    }
    if ((int)t.length() - i > 10) return false; // Tránh tràn kiểu int
    for (; i < (int)t.length(); i++) {
        if (t[i] < '0' || t[i] > '9') return false;
    }
    return true;
}

// Chuyển chuỗi sang int (tự cài đặt để chạy ổn định trên mọi bản Dev-C++/g++)
inline int chuoiSangInt(const std::string& s) {
    std::string t = xoaKhoangTrang(s);
    if (t.empty()) return 0;
    int dau = 1;
    int i = 0;
    if (t[0] == '-') {
        dau = -1;
        i = 1;
    } else if (t[0] == '+') {
        i = 1;
    }
    long long kq = 0;
    for (; i < (int)t.length(); i++) {
        if (t[i] >= '0' && t[i] <= '9') {
            kq = kq * 10 + (t[i] - '0');
        }
    }
    return (int)(kq * dau);
}

// Kiểm tra chuỗi có phải số thực hợp lệ không
inline bool laSoThucHopLe(const std::string& s) {
    std::string t = xoaKhoangTrang(s);
    if (t.empty()) return false;
    int i = 0;
    if (t[0] == '-' || t[0] == '+') {
        if (t.length() == 1) return false;
        i = 1;
    }
    bool coDauCham = false;
    bool coChuSo = false;
    for (; i < (int)t.length(); i++) {
        if (t[i] == '.') {
            if (coDauCham) return false;
            coDauCham = true;
        } else if (t[i] >= '0' && t[i] <= '9') {
            coChuSo = true;
        } else {
            return false;
        }
    }
    return coChuSo;
}

// Chuyển chuỗi sang double (tự cài đặt, chỉ dùng <string>)
inline double chuoiSangDouble(const std::string& s) {
    std::string t = xoaKhoangTrang(s);
    if (t.empty()) return 0.0;
    double dau = 1.0;
    int i = 0;
    if (t[0] == '-') {
        dau = -1.0;
        i = 1;
    } else if (t[0] == '+') {
        i = 1;
    }
    double phanNguyen = 0.0;
    double phanThapPhan = 0.0;
    double heSo = 0.1;
    bool sauDauCham = false;
    for (; i < (int)t.length(); i++) {
        if (t[i] == '.') {
            sauDauCham = true;
        } else if (t[i] >= '0' && t[i] <= '9') {
            int digit = t[i] - '0';
            if (!sauDauCham) {
                phanNguyen = phanNguyen * 10.0 + digit;
            } else {
                phanThapPhan += digit * heSo;
                heSo *= 0.1;
            }
        }
    }
    return dau * (phanNguyen + phanThapPhan);
}

// Định dạng tiền VNĐ có dấu phẩy phân cách hàng nghìn (VD: 29,990,000)
inline std::string dinhDangTien(double tien) {
    long long giaTri = (tien >= 0) ? (long long)(tien + 0.5) : (long long)(tien - 0.5);
    bool am = (giaTri < 0);
    if (am) giaTri = -giaTri;

    if (giaTri == 0) return "0";

    std::string raw = "";
    while (giaTri > 0) {
        char c = (char)('0' + (giaTri % 10));
        raw = c + raw;
        giaTri /= 10;
    }

    std::string kq = "";
    int dem = 0;
    for (int i = (int)raw.length() - 1; i >= 0; i--) {
        if (dem > 0 && dem % 3 == 0) {
            kq = "," + kq;
        }
        kq = raw[i] + kq;
        dem++;
    }
    if (am) kq = "-" + kq;
    return kq;
}

// Kiểm tra năm nhuận
inline bool laNamNhuan(int nam) {
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

// Trả về số ngày tối đa của một tháng
inline int soNgayTrongThang(int thang, int nam) {
    switch (thang) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return laNamNhuan(nam) ? 29 : 28;
        default:
            return 0;
    }
}

// Kiểm tra ngày/tháng/năm hợp lệ
inline bool kiemTraNgayHopLe(const Ngay& d) {
    if (d.nam < 1900 || d.nam > 2100) return false;
    if (d.thang < 1 || d.thang > 12) return false;
    int maxNgay = soNgayTrongThang(d.thang, d.nam);
    return d.ngay >= 1 && d.ngay <= maxNgay;
}

// So sánh 2 ngày: trả về < 0 nếu a < b, 0 nếu bằng nhau, > 0 nếu a > b
inline int soSanhNgay(const Ngay& a, const Ngay& b) {
    if (a.nam != b.nam) return a.nam - b.nam;
    if (a.thang != b.thang) return a.thang - b.thang;
    return a.ngay - b.ngay;
}

// Chuyển số nguyên sang chuỗi (tránh lỗi thiếu std::to_string trên một số bản Dev-C++ cũ)
inline std::string intSangChuoi(int n) {
    if (n == 0) return "0";
    bool am = (n < 0);
    long long v = am ? -(long long)n : (long long)n;
    std::string kq = "";
    while (v > 0) {
        kq = (char)('0' + (v % 10)) + kq;
        v /= 10;
    }
    return am ? ("-" + kq) : kq;
}

// Định dạng ngày thành chuỗi dd/mm/yyyy
inline std::string dinhDangNgay(const Ngay& d) {
    std::string sNgay = (d.ngay < 10 ? "0" : "") + intSangChuoi(d.ngay);
    std::string sThang = (d.thang < 10 ? "0" : "") + intSangChuoi(d.thang);
    std::string sNam = intSangChuoi(d.nam);
    return sNgay + "/" + sThang + "/" + sNam;
}

// Tách chuỗi dạng "dd/mm/yyyy" thành struct Ngay
inline bool tachChuoiNgay(const std::string& s, Ngay& d) {
    std::string t = xoaKhoangTrang(s);
    size_t p1 = t.find('/');
    if (p1 == std::string::npos) return false;
    size_t p2 = t.find('/', p1 + 1);
    if (p2 == std::string::npos) return false;
    if (t.find('/', p2 + 1) != std::string::npos) return false; // Thừa dấu '/'

    std::string sNgay = t.substr(0, p1);
    std::string sThang = t.substr(p1 + 1, p2 - p1 - 1);
    std::string sNam = t.substr(p2 + 1);

    if (!laSoNguyenHopLe(sNgay) || !laSoNguyenHopLe(sThang) || !laSoNguyenHopLe(sNam)) {
        return false;
    }

    d.ngay = chuoiSangInt(sNgay);
    d.thang = chuoiSangInt(sThang);
    d.nam = chuoiSangInt(sNam);
    return kiemTraNgayHopLe(d);
}

// Nhập ngày hợp lệ theo định dạng dd/mm/yyyy
inline void nhapNgay(Ngay& d, const std::string& thongBao) {
    while (true) {
        std::cout << thongBao;
        std::string s;
        std::getline(std::cin, s);
        if (tachChuoiNgay(s, d)) {
            return;
        }
        std::cout << "  [!] Ngay khong hop le! Vui long nhap dung dinh dang dd/mm/yyyy (VD: 15/03/2025).\n";
    }
}

// Kiểm tra số điện thoại Việt Nam: đúng 10 chữ số và bắt đầu bằng '0'
inline bool kiemTraSDT(const std::string& sdt) {
    std::string t = xoaKhoangTrang(sdt);
    if (t.length() != 10 || t[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (t[i] < '0' || t[i] > '9') return false;
    }
    return true;
}

// Nhập chuỗi không rỗng và không chứa ký tự '|' (ký tự phân cách file)
inline std::string nhapChuoiKhongRong(const std::string& thongBao) {
    while (true) {
        std::cout << thongBao;
        std::string s;
        std::getline(std::cin, s);
        s = xoaKhoangTrang(s);
        if (s.empty()) {
            std::cout << "  [!] Khong duoc de trong! Vui long nhap lai.\n";
        } else if (s.find('|') != std::string::npos) {
            std::cout << "  [!] Chuoi khong duoc chua ky tu '|'. Vui long nhap lai.\n";
        } else {
            return s;
        }
    }
}

// Nhập số nguyên nằm trong [minVal, maxVal] (dùng getline để tránh trôi lệnh)
inline int nhapSoNguyen(const std::string& thongBao, int minVal, int maxVal) {
    while (true) {
        std::cout << thongBao;
        std::string s;
        std::getline(std::cin, s);
        if (laSoNguyenHopLe(s)) {
            int val = chuoiSangInt(s);
            if (val >= minVal && val <= maxVal) {
                return val;
            }
        }
        std::cout << "  [!] Vui long nhap so nguyen tu " << minVal << " den " << maxVal << ".\n";
    }
}

// Nhập số thực >= minVal
inline double nhapSoThuc(const std::string& thongBao, double minVal) {
    while (true) {
        std::cout << thongBao;
        std::string s;
        std::getline(std::cin, s);
        if (laSoThucHopLe(s)) {
            double val = chuoiSangDouble(s);
            if (val >= minVal) {
                return val;
            }
        }
        std::cout << "  [!] Vui long nhap so hop le (>= " << dinhDangTien(minVal) << ").\n";
    }
}

// Tách 1 dòng văn bản thành mảng chuỗi theo ký tự phân cách '|' (không dùng STL vector)
inline int tachDongTheoDauGach(const std::string& dong, std::string ketQua[], int maxTruong) {
    int dem = 0;
    size_t start = 0;
    while (dem < maxTruong) {
        size_t pos = dong.find('|', start);
        if (pos == std::string::npos) {
            ketQua[dem++] = xoaKhoangTrang(dong.substr(start));
            break;
        }
        ketQua[dem++] = xoaKhoangTrang(dong.substr(start, pos - start));
        start = pos + 1;
    }
    return dem;
}

#endif
