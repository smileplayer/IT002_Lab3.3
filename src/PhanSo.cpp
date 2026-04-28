#include <iostream>
#include <numeric>
#include <cstdlib>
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

// ===============================================================================
// THIẾT LẬP
// ===============================================================================

/* Hàm tạo mặc định: khởi tạo phân số 0/1.
 * Input  : Không có
 * Output : Đối tượng PhanSo với tu = 0, mau = 1
 */
PhanSo::PhanSo() : tu(0), mau(1) {}

/* Hàm tạo có tham số: khởi tạo phân số với tử và mẫu cho trước, tự rút gọn.
 * Input  : tu (int) – tử số, mau (int) – mẫu số (khác 0)
 * Output : Đối tượng PhanSo đã rút gọn
 */
PhanSo::PhanSo(int tu, int mau) : tu(tu), mau(mau)
{
    rutGon();
}

// ===============================================================================
// GETTER
// ===============================================================================

int PhanSo::getTu()  const { return tu;  }
int PhanSo::getMau() const { return mau; }

// ===============================================================================
// HELPER RIÊNG CỦA LỚP
// ===============================================================================

/* Phương thức: Rút gọn phân số và chuẩn hóa dấu (mẫu luôn dương).
 * Giải thuật :
 *   - Nếu tử = 0: gán mẫu = 1 và kết thúc.
 *   - Tính ƯCLN của |tử| và |mẫu| bằng std::gcd.
 *   - Chia cả tử và mẫu cho ƯCLN.
 *   - Nếu mẫu < 0: đổi dấu cả tử lẫn mẫu (chuẩn hóa dấu).
 * Input  : Không có (thao tác trực tiếp trên tu, mau)
 * Output : tu, mau được cập nhật, không có giá trị trả về
 */
void PhanSo::rutGon()
{
    if (tu == 0)
    {
        mau = 1;
        return;
    }
    int g = gcd(abs(tu), abs(mau));
    tu  /= g;
    mau /= g;
    if (mau < 0)
    {
        tu = -tu;
        mau = -mau;
    }
}

// ===============================================================================
// NHẬP / XUẤT
// ===============================================================================

/* Phương thức: Nhập tử và mẫu từ bàn phím, rút gọn sau khi nhập.
 * Giải thuật : Dùng readInt() cho tử → dùng readInt() cho mẫu, lặp lại
 *              nếu mẫu = 0 → gọi rutGon().
 * Input      : Người dùng nhập hai số nguyên
 * Output     : tu, mau được cập nhật; không có giá trị trả về
 */
void PhanSo::nhap()
{
    tu = readInt("Nhap tu so: ");
    while (true)
    {
        mau = readInt("Nhap mau so (khac 0): ");
        if (mau != 0) break;
        cout << "Mau so khong the bang 0, vui long nhap lai.\n";
    }
    rutGon();
}

/* Phương thức: In phân số ra màn hình.
 * Giải thuật :
 *   - Nếu tử = 0: in "0".
 *   - Nếu mẫu = 1: in tử (số nguyên).
 *   - Còn lại: in "tu/mau".
 * Input  : Không có
 * Output : Phân số được in ra màn hình
 */
void PhanSo::xuat() const
{
    if (tu  == 0) cout << 0 << '\n';
    else if (mau == 1) cout << tu << '\n';
    else cout << tu << '/' << mau << '\n';
}

// ===============================================================================
// TOÁN TỬ
// ===============================================================================

/* Toán tử +: Tính tổng hai phân số.
 * Giải thuật : a/b + c/d = (a*d + b*c) / (b*d), sau đó rút gọn.
 * Input      : b (const PhanSo&) – phân số cộng vào
 * Output     : PhanSo mới là tổng (đã rút gọn)
 */
PhanSo PhanSo::operator+(const PhanSo& b) const
{
    return PhanSo(tu * b.mau + mau * b.tu, mau * b.mau);
}

/* Toán tử <: So sánh hai phân số.
 * Giải thuật : a/b < c/d ⟺ a*d < c*b (với b, d > 0, đảm bảo bởi rutGon).
 * Input      : b (const PhanSo&) – phân số so sánh
 * Output     : true nếu phân số hiện tại nhỏ hơn b
 */
bool PhanSo::operator<(const PhanSo& b) const
{
    return tu * b.mau < b.tu * mau;
}
