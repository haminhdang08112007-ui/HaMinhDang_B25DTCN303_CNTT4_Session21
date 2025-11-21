#include <stdio.h>
#include <string.h>

#define MAX 100

// Khai báo struct Sách
typedef struct {
    char ma[20];
    char ten[50];
    char tacGia[50];
    float gia;
    char theLoai[30];
} Sach;

// Hàm nh?p thông tin 1 cu?n sách
void nhap1Sach(Sach *s) {
    printf("Nhap ma sach: ");
    scanf("%s", s->ma);
    getchar();

    printf("Nhap ten sach: ");
    fgets(s->ten, sizeof(s->ten), stdin);
    s->ten[strcspn(s->ten, "\n")] = '\0';

    printf("Nhap ten tac gia: ");
    fgets(s->tacGia, sizeof(s->tacGia), stdin);
    s->tacGia[strcspn(s->tacGia, "\n")] = '\0';

    printf("Nhap gia sach: ");
    scanf("%f", &s->gia);
    getchar();

    printf("Nhap the loai: ");
    fgets(s->theLoai, sizeof(s->theLoai), stdin);
    s->theLoai[strcspn(s->theLoai, "\n")] = '\0';
}

// Hi?n th? 1 sách
void hien1Sach(Sach s) {
    printf("%-10s | %-20s | %-15s | %8.2f | %-15s\n",
           s.ma, s.ten, s.tacGia, s.gia, s.theLoai);
}

// Nh?p danh sách sách
void nhapDanhSach(Sach a[], int *n) {
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();
    
    for (int i = 0; i < *n; i++) {
        printf("\nNhap thong tin sach thu %d:\n", i + 1);
        nhap1Sach(&a[i]);
    }
}

// Hi?n th? danh sách sách
void hienDanhSach(Sach a[], int n) {
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    printf("\n%-10s | %-20s | %-15s | %-8s | %-15s\n",
           "Ma", "Ten sach", "Tac gia", "Gia", "The loai");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        hien1Sach(a[i]);
    }
}

// Thêm sách vào v? trí
void themSach(Sach a[], int *n) {
    int vt;
    if (*n >= MAX) {
        printf("Mang da day!\n");
        return;
    }

    printf("Nhap vi tri muon them (0 -> %d): ", *n);
    scanf("%d", &vt);
    getchar();

    if (vt < 0 || vt > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > vt; i--) {
        a[i] = a[i - 1];
    }

    printf("Nhap thong tin sach muon them:\n");
    nhap1Sach(&a[vt]);
    (*n)++;

    printf("Them thanh cong!\n");
}

// Xóa sách theo m?
void xoaSachTheoMa(Sach a[], int *n) {
    char maXoa[20];
    printf("Nhap ma sach can xoa: ");
    scanf("%s", maXoa);

    int vt = -1;
    for (int i = 0; i < *n; i++) {
        if (strcmp(a[i].ma, maXoa) == 0) {
            vt = i;
            break;
        }
    }

    if (vt == -1) {
        printf("Khong tim thay ma sach!\n");
        return;
    }

    for (int i = vt; i < *n - 1; i++) {
        a[i] = a[i + 1];
    }
    (*n)--;

    printf("Xoa thanh cong!\n");
}

// C?p nh?t thông tin sách theo m?
void capNhatSach(Sach a[], int n) {
    char ma[20];
    printf("Nhap ma sach can cap nhat: ");
    scanf("%s", ma);
    getchar();

    for (int i = 0; i < n; i++) {
        if (strcmp(a[i].ma, ma) == 0) {
            printf("Nhap thong tin moi cho sach:\n");
            nhap1Sach(&a[i]);
            printf("Cap nhat thanh cong!\n");
            return;
        }
    }

    printf("Khong tim thay ma sach!\n");
}

// S?p x?p theo giá
void sapXep(Sach a[], int n, int tang) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((tang && a[i].gia > a[j].gia) ||
                (!tang && a[i].gia < a[j].gia)) {
                Sach tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
        }
    }
    printf("Sap xep thanh cong!\n");
}

// T?m ki?m theo tên sách
void timKiemTheoTen(Sach a[], int n) {
    char key[50];
    getchar();
    printf("Nhap ten sach can tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strstr(a[i].ten, key) != NULL) {
            hien1Sach(a[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay sach!\n");
}

// ===================== MAIN =====================

int main() {
    Sach ds[MAX];
    int n = 0, choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma\n");
        printf("5. Cap nhat thong tin sach theo ma\n");
        printf("6. Sap xep sach theo gia (1.Tang | 2.Giam)\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("0. Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapDanhSach(ds, &n); break;
            case 2: hienDanhSach(ds, n); break;
            case 3: themSach(ds, &n); break;
            case 4: xoaSachTheoMa(ds, &n); break;
            case 5: capNhatSach(ds, n); break;
            case 6: {
                int c;
                printf("Nhap lua chon (1. Tang | 2. Giam): ");
                scanf("%d", &c);
                sapXep(ds, n, c == 1);
                break;
            }
            case 7: timKiemTheoTen(ds, n); break;
            case 0: printf("Thoat chuong trinh...\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);

    return 0;
}

