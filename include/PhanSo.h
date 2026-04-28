#ifndef PHANSO_H
#define PHANSO_H

class PhanSo
{
private:
    int tu, mau;

    /* Rút gọn phân số và chuẩn hóa dấu (mẫu luôn dương).
     * Dùng nội bộ sau mỗi lần tạo hoặc tính toán.
     */
    void rutGon();

public:
    // === THIẾT LẬP ===========================================================

    PhanSo(); // Khởi tạo phân số 0/1
    PhanSo(int tu, int mau); // Khởi tạo phân số với tử và mẫu cho trước

    // === GETTER ==============================================================

    int getTu()  const; // Trả về tử số
    int getMau() const; // Trả về mẫu số

    // === NHẬP / XUẤT ==========================================================

    void nhap(); // Nhập tử và mẫu từ bàn phím (có kiểm tra mẫu ≠ 0)
    void xuat() const; // In phân số ra màn hình

    // === TOÁN TỬ ==============================================================

    PhanSo operator+(const PhanSo& b) const; // Cộng hai phân số
    bool operator<(const PhanSo& b) const; // So sánh nhỏ hơn
};

#endif // PHANSO_H
