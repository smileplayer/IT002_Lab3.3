#ifndef CDSPHANSO_H
#define CDSPHANSO_H
#include "PhanSo.h"
#include <vector>

class cDSPhanSo
{
private:
    std::vector<PhanSo> danhSach;

public:
    // === THIẾT LẬP ============================================================

    cDSPhanSo(); // Hàm tạo mặc định (danh sách rỗng)

    // === NHẬP / XUẤT ==========================================================

    void nhap(); // Nhập số phần tử và từng phân số từ bàn phím
    void xuat() const;  // In toàn bộ danh sách ra màn hình

    // === TÍNH TOÁN ============================================================

    PhanSo tinhTong() const; // Tính tổng tất cả phân số trong danh sách
    PhanSo timMax() const; // Tìm phân số lớn nhất
    PhanSo timMin() const; // Tìm phân số nhỏ nhất
    bool timPrimeTuMax(PhanSo& result) const; // Tìm phân số có tử là số nguyên tố lớn nhất

    // === SẮP XẾP ==============================================================

    void sapXepTang(); // Sắp xếp danh sách tăng dần
    void sapXepGiam(); // Sắp xếp danh sách giảm dần
};

#endif // CDSPHANSO_H
