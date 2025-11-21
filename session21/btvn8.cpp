#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char ma[20];
    char ten[50];
    float giaNhap;
    float giaBan;
    int soLuong;
} SanPham;

SanPham ds[MAX];
int n = 0;
float doanhThu = 0;

// ============================ HÀM NH?P 1 S?N PH?M ============================

void nhap1SP(SanPham *sp) {
    printf("Nhap ma san pham: ");
    scanf("%s", sp->ma);
    getchar();

    printf("Nhap ten san pham: ");
    fgets(sp->ten, sizeof(sp->ten), stdin);
    sp->ten[strcspn(sp->ten, "\n")] = '\0';

    printf("Gia nhap: ");
    scanf("%f", &sp->giaNhap);

    printf("Gia ban: ");
    scanf("%f", &sp->giaBan);

    printf("So luong: ");
    scanf("%d", &sp->soLuong);
}

// ============================ HI?N TH? 1 S?N PH?M ============================

void hien1SP(SanPham sp) {
    printf("%-10s | %-20s | %8.2f | %8.2f | %5d\n",
           sp.ma, sp.ten, sp.giaNhap, sp.giaBan, sp.soLuong);
}

// ============================ NH?P DANH SÁCH BAN Ð?U ============================

void nhapDanhSach() {
    printf("Nhap so luong san pham: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n--- Nhap san pham thu %d ---\n", i + 1);
        nhap1SP(&ds[i]);

        doanhThu -= ds[i].soLuong * ds[i].giaNhap;  // gi?m doanh thu theo yêu c?u
    }

    printf("\nNhap danh sach ban dau thanh cong!\n");
}

// ============================ HI?N TH? DANH SÁCH ============================

void hienDanhSach() {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n%-10s | %-20s | %-8s | %-8s | %-5s\n",
           "Ma", "Ten SP", "Nhap", "Ban", "SL");
    printf("-------------------------------------------------------------\n");

    for (int i = 0; i < n; i++)
        hien1SP(ds[i]);
}

// ============================ T?M THEO M? ============================

int timTheoMa(char ma[]) {
    for (int i = 0; i < n; i++)
        if (strcmp(ds[i].ma, ma) == 0)
            return i;
    return -1;
}

// ============================ NH?P THÊM S?N PH?M ============================

void nhapSanPham() {
    SanPham sp;
    printf("\nNhap thong tin san pham can nhap them:\n");
    nhap1SP(&sp);

    int vt = timTheoMa(sp.ma);

    if (vt != -1) { // ð? t?n t?i ? ch? tãng s? lý?ng
        ds[vt].soLuong += sp.soLuong;
        doanhThu -= sp.soLuong * sp.giaNhap;
        printf("Da tang so luong san pham co san!\n");
    } else { // thêm m?i
        ds[n++] = sp;
        doanhThu -= sp.soLuong * sp.giaNhap;
        printf("Da them san pham moi!\n");
    }
}

// ============================ C?P NH?T THÔNG TIN ============================

void capNhat() {
    char ma[20];
    printf("Nhap ma san pham can cap nhat: ");
    scanf("%s", ma);
    getchar();

    int vt = timTheoMa(ma);
    if (vt == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Nhap thong tin moi:\n");
    nhap1SP(&ds[vt]);
    printf("Cap nhat thanh cong!\n");
}

// ============================ S?P X?P S?N PH?M ============================

void sapXep(int tang) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((tang && ds[i].giaBan > ds[j].giaBan) ||
                (!tang && ds[i].giaBan < ds[j].giaBan)) {
                SanPham tmp = ds[i];
                ds[i] = ds[j];
                ds[j] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

// ============================ T?M KI?M S?N PH?M ============================

void timKiem() {
    char key[50];
    getchar();
    printf("Nhap ten san pham can tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(ds[i].ten, key) != NULL) {
            hien1SP(ds[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay!\n");
}

// ============================ BÁN S?N PH?M ============================

void banSanPham() {
    char ma[20];
    printf("Nhap ma san pham can ban: ");
    scanf("%s", ma);

    int vt = timTheoMa(ma);
    if (vt == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    if (ds[vt].soLuong == 0) {
        printf("San pham da het hang!\n");
        return;
    }

    int sl;
    printf("Nhap so luong can ban: ");
    scanf("%d", &sl);

    if (sl > ds[vt].soLuong) {
        printf("Khong con du hang!\n");
        return;
    }

    ds[vt].soLuong -= sl;
    doanhThu += sl * ds[vt].giaBan;

    printf("Ban thanh cong!\n");
}

// ============================ MAIN ============================

int main() {
    int choice;

    do {
        printf("\n================ MENU ================\n");
        printf("1. Nhap so luong va thong tin san pham\n");
        printf("2. Hien thi danh sach san pham\n");
        printf("3. Nhap san pham (them/sl tang)\n");
        printf("4. Cap nhat thong tin san pham\n");
        printf("5. Sap xep san pham theo gia (1.Tang / 2.Giam)\n");
        printf("6. Tim kiem san pham\n");
        printf("7. Ban san pham\n");
        printf("8. Xem doanh thu hien tai\n");
        printf("0. Thoat\n");
        printf("Lua chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapDanhSach(); break;
            case 2: hienDanhSach(); break;
            case 3: nhapSanPham(); break;
            case 4: capNhat(); break;
            case 5: {
                int c;
                printf("1. Tang\n2. Giam\nNhap lua chon: ");
                scanf("%d", &c);
                sapXep(c == 1);
                break;
            }
            case 6: timKiem(); break;
            case 7: banSanPham(); break;
            case 8: printf("Doanh thu hien tai: %.2f\n", doanhThu); break;
            case 0: printf("Thoat chuong trinh...\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

