#include <iostream>
#include "cDSPhanSo.h"

using namespace std;

int main()
{
    cDSPhanSo a;

    cout << "=== NHAP DANH SACH PHAN SO ===\n";
    a.nhap();

    cout << "\n=== DANH SACH PHAN SO ===\n";
    a.xuat();

    // ===== Tính toán ================================
    cout << "\nTong cac phan so: ";
    a.tinhTong().xuat();

    cout << "Phan so lon nhat: ";
    a.timMax().xuat();

    cout << "Phan so nho nhat: ";
    a.timMin().xuat();

    cout << "Phan so co tu la so nguyen to lon nhat: ";
    PhanSo result;
    if (a.timPrimeTuMax(result)) result.xuat();

    // ===== Sắp xếp ==================================
    cout << "\n=== SAP XEP TANG DAN ===\n";
    a.sapXepTang();
    a.xuat();

    cout << "\n=== SAP XEP GIAM DAN ===\n";
    a.sapXepGiam();
    a.xuat();

    return 0;
}
