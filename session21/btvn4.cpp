#include <stdio.h>
#include <string.h>

// Khai báo struct Book
struct Book {
    char title[100];
    char author[50];
    float price;
};

int main() {
    struct Book books[3];

    // Nh?p thông tin 3 cu?n sách
    for (int i = 0; i < 3; i++) {
        printf("\nNhap thong tin sach thu %d:\n", i + 1);

        printf("Ten sach: ");
        fgets(books[i].title, sizeof(books[i].title), stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';

        printf("Tac gia: ");
        fgets(books[i].author, sizeof(books[i].author), stdin);
        books[i].author[strcspn(books[i].author, "\n")] = '\0';

        printf("Gia sach: ");
        scanf("%f", &books[i].price);
        getchar();  // Xóa k? t? Enter c?n l?i
    }

    // In thông tin 3 cu?n sách
    printf("\n----- Danh sach sach -----\n");
    for (int i = 0; i < 3; i++) {
        printf("\nSach %d:\n", i + 1);
        printf("Ten sach: %s\n", books[i].title);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia: %.2f\n", books[i].price);
    }

    return 0;
}

