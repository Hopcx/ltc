#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char ten;
    int soThanhVien;
} DoiBong;

DoiBong *docDanhSach(const char *tenTep, int *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return NULL;
    }
    if (fscanf(f, "%d", n) != 1 || *n <= 0 ||
        (size_t)*n > SIZE_MAX / sizeof(DoiBong)) {
        fprintf(stderr, "So doi bong khong hop le.\n");
        fclose(f);
        return NULL;
    }

    DoiBong *a = malloc((size_t)*n * sizeof *a);
    if (a == NULL) {
        fprintf(stderr, "Khong du bo nho de doc danh sach doi bong.\n");
        fclose(f);
        return NULL;
    }
    for (int i = 0; i < *n; ++i) {
        if (fscanf(f, " %c %d", &a[i].ten, &a[i].soThanhVien) != 2 ||
            a[i].ten < 'A' || a[i].ten > 'Z' || a[i].soThanhVien <= 0) {
            fprintf(stderr, "Thong tin doi thu %d khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return NULL;
        }
    }
    fclose(f);
    return a;
}

void inDanhSach(const DoiBong *a, int n) {
    printf("Danh sach %d doi bong:\n", n);
    for (int i = 0; i < n; ++i) {
        printf("Doi %c: %d thanh vien\n", a[i].ten, a[i].soThanhVien);
    }
}

void inDoiDongNhat(const DoiBong *a, int n) {
    int lonNhat = a[0].soThanhVien;
    for (int i = 1; i < n; ++i) {
        if (a[i].soThanhVien > lonNhat) {
            lonNhat = a[i].soThanhVien;
        }
    }

    printf("Cac doi dong thanh vien nhat (%d thanh vien):", lonNhat);
    for (int i = 0; i < n; ++i) {
        if (a[i].soThanhVien == lonNhat) {
            printf(" %c", a[i].ten);
        }
    }
    putchar('\n');
}

void sapXepTheoTen(DoiBong *a, int n) {
    for (int i = 1; i < n; ++i) {
        DoiBong doi = a[i];
        int j = i;
        while (j > 0 && a[j - 1].ten > doi.ten) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = doi;
    }
}

int ghiDanhSach(const char *tenTep, const DoiBong *a, int n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = fprintf(f, "%d\n", n) >= 0;
    for (int i = 0; i < n && ok; ++i) {
        ok = fprintf(f, "%c %d\n", a[i].ten, a[i].soThanhVien) >= 0;
    }
    if (fclose(f) != 0) {
        ok = 0;
    }
    if (!ok) {
        fprintf(stderr, "Loi khi ghi %s.\n", tenTep);
    }
    return ok;
}

int main(void) {
    int n;
    DoiBong *a = docDanhSach("Bong.txt", &n);
    if (a == NULL) {
        return EXIT_FAILURE;
    }

    inDanhSach(a, n);
    inDoiDongNhat(a, n);
    sapXepTheoTen(a, n);
    int ok = ghiDanhSach("DoiBong.txt", a, n);
    free(a);
    if (!ok) {
        return EXIT_FAILURE;
    }
    puts("Da ghi danh sach sap xep theo ten vao DoiBong.txt.");
    return EXIT_SUCCESS;
}
