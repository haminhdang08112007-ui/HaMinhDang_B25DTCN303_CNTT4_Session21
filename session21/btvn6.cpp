#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

// Hàm t?m ki?m h?c sinh theo tên
void searchStudent(struct Student students[], int size, char name[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(students[i].name, name) == 0) {
            printf("\n--- Thông tin h?c sinh t?m th?y ---\n");
            printf("Tên: %s\n", students[i].name);
            printf("Tu?i: %d\n", students[i].age);
            printf("Ði?m trung b?nh: %.2f\n", students[i].grade);
            return;
        }
    }
    printf("\nKhông t?m th?y h?c sinh có tên \"%s\".\n", name);
}

int main() {
    struct Student students[5];

    printf("=== Nh?p thông tin 5 h?c sinh ===\n");
    for (int i = 0; i < 5; i++) {
        printf("\nH?c sinh %d:\n", i + 1);

        printf("Nh?p tên: ");
        fflush(stdin);
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = '\0'; // Xóa k? t? xu?ng d?ng

        printf("Nh?p tu?i: ");
        scanf("%d", &students[i].age);

        printf("Nh?p ði?m trung b?nh: ");
        scanf("%f", &students[i].grade);

        getchar(); // ð?c b? k? t? Enter c?n l?i
    }

    char searchName[50];
    printf("\nNh?p tên h?c sinh c?n t?m: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    searchStudent(students, 5, searchName);

    return 0;
}

