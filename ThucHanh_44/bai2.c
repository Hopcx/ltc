#include <errno.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoTen[256];
    char lop[64];
    double diem;
    char hanhKiem[128];
} HocSinh;

int docDong(FILE *f, char *s, int kichThuoc) {
    if (fgets(s, kichThuoc, f) == NULL ||
        (strchr(s, '\n') == NULL && !feof(f))) {
        return 0;
    }
    s[strcspn(s, "\r\n")] = '\0';
    return s[0] != '\0';
}

int docSoLuong(FILE *f, size_t *n) {
    char dong[64], *cuoi;
    if (!docDong(f, dong, sizeof dong)) {
        return 0;
    }
    errno = 0;
    long soLuong = strtol(dong, &cuoi, 10);
    if (cuoi == dong || errno == ERANGE || soLuong < 0 ||
        cuoi[strspn(cuoi, " \t\v\f")] != '\0' ||
        (uintmax_t)soLuong > SIZE_MAX / sizeof(HocSinh)) {
        return 0;
    }
    *n = (size_t)soLuong;
    return 1;
}

int docHocSinh(FILE *f, HocSinh *h) {
    char diem[64], du;
    return docDong(f, h->hoTen, sizeof h->hoTen) &&
           docDong(f, h->lop, sizeof h->lop) &&
           docDong(f, diem, sizeof diem) &&
           sscanf(diem, "%lf %c", &h->diem, &du) == 1 && isfinite(h->diem) &&
           docDong(f, h->hanhKiem, sizeof h->hanhKiem);
}

int docDanhSach(const char *tenTep, HocSinh **danhSach, size_t *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }
    if (!docSoLuong(f, n)) {
        fprintf(stderr, "So hoc sinh khong hop le.\n");
        fclose(f);
        return 0;
    }

    HocSinh *a = NULL;
    if (*n > 0) {
        a = malloc(*n * sizeof *a);
        if (a == NULL) {
            fprintf(stderr, "Khong du bo nho de doc danh sach hoc sinh.\n");
            fclose(f);
            return 0;
        }
    }
    for (size_t i = 0; i < *n; ++i) {
        if (!docHocSinh(f, &a[i])) {
            fprintf(stderr, "Ban ghi hoc sinh thu %zu khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    *danhSach = a;
    return 1;
}

/* Sap xep chen theo ten lop, giu thu tu nhap cua hoc sinh cung lop. */
void sapXepTheoLop(HocSinh *a, size_t n) {
    for (size_t i = 1; i < n; ++i) {
        HocSinh h = a[i];
        size_t j = i;
        while (j > 0 && strcmp(a[j - 1].lop, h.lop) > 0) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = h;
    }
}

void inDiemThapNhatTheoLop(const HocSinh *a, size_t n, const char *lop) {
    size_t viTri = n;
    for (size_t i = 0; i < n; ++i) {
        if (strcmp(a[i].lop, lop) == 0 && (viTri == n || a[i].diem < a[viTri].diem)) {
            viTri = i;
        }
    }
    if (viTri == n) {
        printf("Khong co hoc sinh thuoc lop %s.\n", lop);
        return;
    }

    double diemMin = a[viTri].diem;
    printf("Hoc sinh lop %s co diem thap nhat (%g diem):\n", lop, diemMin);
    for (size_t i = 0; i < n; ++i) {
        if (strcmp(a[i].lop, lop) == 0 && a[i].diem == diemMin) {
            printf("%s | Lop: %s | Diem: %g | Hanh kiem: %s\n",
                   a[i].hoTen, a[i].lop, a[i].diem, a[i].hanhKiem);
        }
    }
}

int ghiDanhSach(const char *tenTep, const HocSinh *a, size_t n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = fprintf(f, "%zu\n", n) >= 0;
    for (size_t i = 0; i < n && ok; ++i) {
        ok = fprintf(f, "%s\n%s\n%.*g\n%s\n", a[i].hoTen, a[i].lop,
                     DBL_DECIMAL_DIG, a[i].diem, a[i].hanhKiem) >= 0;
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
    HocSinh *a;
    size_t n;
    if (!docDanhSach("input.txt", &a, &n)) {
        return EXIT_FAILURE;
    }
    sapXepTheoLop(a, n);

    char lop[64];
    printf("Nhap ten lop can tim: ");
    if (!docDong(stdin, lop, sizeof lop)) {
        fprintf(stderr, "Ten lop khong hop le.\n");
        free(a);
        return EXIT_FAILURE;
    }
    inDiemThapNhatTheoLop(a, n, lop);

    int ok = ghiDanhSach("output.txt", a, n);
    free(a);
    if (!ok) {
        return EXIT_FAILURE;
    }
    puts("Da ghi danh sach sap xep theo lop vao output.txt.");
    return EXIT_SUCCESS;
}
