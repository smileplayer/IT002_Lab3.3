#include <iostream>
#include <algorithm>
#include "cDSPhanSo.h"
#include "PhanSo.h"

using namespace std;

// ===============================================================================
// HÀM HỖ TRỢ (chỉ dùng nội bộ file)
// ===============================================================================

/* Hàm đọc số nguyên từ bàn phím, lặp lại nếu người dùng nhập sai.
 * Input   : prompt (const char*) – chuỗi nhắc nhập
 * Output  : val (int) – số nguyên hợp lệ
 * Giải thuật:
 *   1. In chuỗi prompt ra màn hình.
 *   2. Đọc giá trị vào val bằng cin >>.
 *   3. Nếu cin.fail() (nhập ký tự không phải số):
 *      - Gọi cin.clear() để xóa cờ lỗi.
 *      - Gọi cin.ignore() để bỏ dữ liệu rác trong buffer.
 *      - In thông báo lỗi và quay lại bước 1.
 *   4. Nếu hợp lệ, trả về val.
 */
static int readInt(const char* prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (!cin.fail()) return val;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Vui long nhap so nguyen.\n";
    }
}

/* Hàm kiểm tra một số nguyên có phải số nguyên tố không.
 * Input   : n (int) – số cần kiểm tra
 * Output  : true nếu n là số nguyên tố, false nếu không
 * Giải thuật:
 *   - n < 2: không phải nguyên tố.
 *   - n < 4: là nguyên tố (2 và 3).
 *   - Chia hết cho 2 hoặc 3: không phải nguyên tố.
 *   - Kiểm tra các ước từ 5 đến sqrt(n), bước nhảy 6 (dạng 6k±1).
 */
static bool isPrime(int n)
{
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    return true;
}

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo mặc định: danh sách phân số rỗng.
 * Input  : Không có
 * Output : Đối tượng cDSPhanSo với vector rỗng
 */
cDSPhanSo::cDSPhanSo() {}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Phương thức: Nhập số phần tử và từng phân số từ bàn phím.
 * Giải thuật : Đọc soPhanTu (> 0) → resize vector → gọi nhap() cho từng phần tử.
 * Input      : Người dùng nhập số lượng và tọa độ từng phân số
 * Output     : danhSach được cập nhật; không có giá trị trả về
 */
void cDSPhanSo::nhap()
{
    int soPhanTu;
    while (true)
    {
        soPhanTu = readInt("Nhap so phan tu: ");
        if (soPhanTu > 0) break;
        cout << "So phan tu phai la so nguyen duong, vui long nhap lai.\n";
    }

    danhSach.resize(soPhanTu);
    for (int i = 0; i < soPhanTu; ++i)
    {
        cout << "Nhap phan so thu " << i + 1 << ":\n";
        danhSach[i].nhap();
    }
}

/* Phương thức: In toàn bộ danh sách phân số ra màn hình.
 * Giải thuật : In tiêu đề → duyệt vector, gọi xuat() cho từng phần tử.
 * Input      : Không có
 * Output     : Danh sách phân số được in ra màn hình
 */
void cDSPhanSo::xuat() const
{
    cout << "Danh sach gom " << danhSach.size() << " phan so:\n";
    for (size_t i = 0; i < danhSach.size(); ++i)
    {
        cout << "  Phan so thu " << i + 1 << ": ";
        danhSach[i].xuat();
    }
}

// ===============================================================================
// TÍNH TOÁN
// ===============================================================================

/* Phương thức: Tính tổng tất cả phân số trong danh sách.
 * Giải thuật : Khởi tạo result = 0/1 → cộng dồn từng phần tử bằng operator+.
 * Input      : Không có
 * Output     : PhanSo mới (đã rút gọn) là tổng các phân số trong danhSach
 */
PhanSo cDSPhanSo::tinhTong() const
{
    PhanSo result;
    for (size_t i = 0; i < danhSach.size(); ++i)
        result = result + danhSach[i];
    return result;
}

/* Phương thức: Tìm phân số lớn nhất trong danh sách.
 * Giải thuật : Gán max = phần tử đầu → duyệt từ phần tử thứ 2,
 *              cập nhật max nếu tìm được phần tử lớn hơn (dùng operator<).
 * Input      : Không có
 * Output     : PhanSo lớn nhất
 */
PhanSo cDSPhanSo::timMax() const
{
    PhanSo maxPS = danhSach[0];
    for (size_t i = 1; i < danhSach.size(); ++i)
        if (maxPS < danhSach[i])
            maxPS = danhSach[i];
    return maxPS;
}

/* Phương thức: Tìm phân số nhỏ nhất trong danh sách.
 * Giải thuật : Gán min = phần tử đầu → duyệt từ phần tử thứ 2,
 *              cập nhật min nếu tìm được phần tử nhỏ hơn (dùng operator<).
 * Input      : Không có
 * Output     : PhanSo nhỏ nhất
 */
PhanSo cDSPhanSo::timMin() const
{
    PhanSo minPS = danhSach[0];
    for (size_t i = 1; i < danhSach.size(); ++i)
        if (danhSach[i] < minPS)
            minPS = danhSach[i];
    return minPS;
}

/* Phương thức: Tìm phân số có tử là số nguyên tố lớn nhất.
 * Giải thuật :
 *   1. Duyệt toàn bộ danh sách, tìm phần tử đầu tiên có tử là nguyên tố
 *      để khởi tạo primeMax.
 *   2. Tiếp tục duyệt phần còn lại, cập nhật nếu gặp tử nguyên tố lớn hơn.
 *   3. Nếu không có phần tử nào có tử là nguyên tố: in thông báo và trả về false.
 * Input      : result (Phanso&) - biến lưu kết quả
 * Output     : true và PhanSo có tử nguyên tố lớn nhất, false nếu không tìm được.
 */
bool cDSPhanSo::timPrimeTuMax(PhanSo& result) const
{
    // Bước 1: Tìm phần tử đầu tiên có tử nguyên tố
    size_t pos = danhSach.size(); // pos = size nghĩa là chưa tìm được
    for (size_t i = 0; i < danhSach.size(); ++i)
    {
        if (isPrime(danhSach[i].getTu()))
        {
            pos = i;
            break;
        }
    }

    if (pos == danhSach.size())
    {
        cout << "\n(Khong co phan so nao co tu la so nguyen to.)\n";
        return false;
    }

    // Bước 2: Duyệt phần còn lại, cập nhật nếu tìm được tử nguyên tố lớn hơn
    for (size_t i = pos + 1; i < danhSach.size(); ++i)
    {
        int tu = danhSach[i].getTu();
        if (isPrime(tu) && danhSach[pos].getTu() < tu)
            pos = i;
    }

    // Bước 3: Gán kết quả tìm được vào biến result;
    result = danhSach[pos];

    return true;
}

// ===============================================================================
// SẮP XẾP
// ===============================================================================

/* Phương thức: Sắp xếp danh sách phân số theo thứ tự tăng dần.
 * Giải thuật : Dùng std::sort với operator< đã định nghĩa trong PhanSo.
 * Input      : Không có
 * Output     : danhSach được sắp xếp tăng dần
 */
void cDSPhanSo::sapXepTang()
{
    sort(danhSach.begin(), danhSach.end());
}

/* Phương thức: Sắp xếp danh sách phân số theo thứ tự giảm dần.
 * Giải thuật : Dùng std::sort với comparator đảo ngược của operator<.
 * Input      : Không có
 * Output     : danhSach được sắp xếp giảm dần
 */
void cDSPhanSo::sapXepGiam()
{
    sort(danhSach.begin(), danhSach.end(), [](const PhanSo& a, const PhanSo& b) {
        return b < a;
    });
}
