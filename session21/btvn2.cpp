#include <stdio.h>
#include <string.h>

// Khai báo struct Student
struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student student1;

    // Nh?p thông tin t? bàn phím
    printf("Nhap ten hoc sinh: ");
    fgets(student1.name, sizeof(student1.name), stdin);
    student1.name[strcspn(student1.name, "\n")] = '\0'; // Xóa k? t? xu?ng d?ng

    printf("Nhap tuoi: ");
    scanf("%d", &student1.age);

    printf("Nhap diem trung binh: ");
    scanf("%f", &student1.grade);

    // In thông tin h?c sinh
    printf("\n--- Thong tin hoc sinh ---\n");
    printf("Ten: %s\n", student1.name);
    printf("Tuoi: %d\n", student1.age);
    printf("Diem trung binh: %.2f\n", student1.grade);

    return 0;
}

