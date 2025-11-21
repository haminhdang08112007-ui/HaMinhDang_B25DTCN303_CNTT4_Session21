#include <stdio.h>
#include <string.h>

// Khai báo struct Car
struct Car {
    char model[50];
    int year;
    float price;
};

int main() {
    // Kh?i t?o bi?n myCar ki?u Car
    struct Car myCar;

    // Gán giá tr? cho các thu?c tính
    strcpy(myCar.model, "Toyota Camry");
    myCar.year = 2020;
    myCar.price = 850000000;   // 850 tri?u

    // In thông tin xe ra màn h?nh
    printf("Thong tin xe:\n");
    printf("Mau xe: %s\n", myCar.model);
    printf("Nam san xuat: %d\n", myCar.year);
    printf("Gia xe: %.2f VND\n", myCar.price);

    return 0;
}

