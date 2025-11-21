#include <stdio.h>
#include <string.h>

// Khai báo struct Product
struct Product {
    char name[50];
    float price;
    int quantity;
};

int main() {
    struct Product products[5];
    float totalValue = 0;

    // Nh?p thông tin 5 s?n ph?m
    for (int i = 0; i < 5; i++) {
        printf("\nNhap thong tin san pham thu %d:\n", i + 1);

        printf("Ten san pham: ");
        fgets(products[i].name, sizeof(products[i].name), stdin);
        products[i].name[strcspn(products[i].name, "\n")] = '\0';

        printf("Gia san pham: ");
        scanf("%f", &products[i].price);

        printf("So luong: ");
        scanf("%d", &products[i].quantity);

        getchar(); // Xóa Enter c?n l?i trong b? ð?m
    }

    // Tính t?ng giá tr?
    for (int i = 0; i < 5; i++) {
        totalValue += products[i].price * products[i].quantity;
    }

    // In t?ng giá tr?
    printf("\nTong gia tri cua tat ca san pham: %.2f\n", totalValue);

    return 0;
}

