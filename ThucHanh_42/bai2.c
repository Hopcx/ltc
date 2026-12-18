#include <errno.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char ten[256];
    char mon;
    double diem;
    char cauLacBo[256];
} VanDongVien;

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
        (uintmax_t)soLuong > SIZE_MAX / sizeof(VanDongVien)) {
        return 0;
    }
    *n = (size_t)soLuong;
    return 1;
}

int docVanDongVien(FILE *f, VanDongVien *v) {
    char mon[16], diem[64], du;
    return docDong(f, v->ten, sizeof v->ten) &&
           docDong(f, mon, sizeof mon) &&
           sscanf(mon, " %c %c", &v->mon, &du) == 1 &&
           strchr("ABC", v->mon) != NULL &&
           docDong(f, diem, sizeof diem) &&
           sscanf(diem, "%lf %c", &v->diem, &du) == 1 &&
           isfinite(v->diem) && v->diem >= 0.0 && v->diem <= 100.0 &&
           docDong(f, v->cauLacBo, sizeof v->cauLacBo);
}

int docDanhSach(const char *tenTep, VanDongVien **danhSach, size_t *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }
    if (!docSoLuong(f, n)) {
        fprintf(stderr, "So van dong vien khong hop le.\n");
        fclose(f);
        return 0;
    }

    VanDongVien *a = NULL;
    if (*n > 0) {
        a = malloc(*n * sizeof *a);
        if (a == NULL) {
            fprintf(stderr, "Khong du bo nho de doc danh sach.\n");
            fclose(f);
            return 0;
        }
    }
    for (size_t i = 0; i < *n; ++i) {
        if (!docVanDongVien(f, &a[i])) {
            fprintf(stderr, "Ban ghi van dong vien thu %zu khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    *danhSach = a;
    return 1;
}

/* Sap xep chen giu nguyen thu tu nhap cua cac van dong vien cung mon. */
void sapXepTheoMon(VanDongVien *a, size_t n) {
    for (size_t i = 1; i < n; ++i) {
        VanDongVien v = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1].mon > v.mon) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = v;
    }
}

void inDiemThapNhat(const VanDongVien *a, size_t n) {
    if (n == 0) {
        puts("Danh sach rong.");
        return;
    }

    double min = a[0].diem;
    for (size_t i = 1; i < n; ++i) {
        if (a[i].diem < min) {
            min = a[i].diem;
        }
    }
    printf("Van dong vien co diem thap nhat (%g diem):\n", min);
    for (size_t i = 0; i < n; ++i) {
        if (a[i].diem == min) {
            printf("%s | Mon %c | %s\n", a[i].ten, a[i].mon, a[i].cauLacBo);
        }
    }
}

int ghiDanhSach(const char *tenTep, const VanDongVien *a, size_t n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = fprintf(f, "%zu\n", n) >= 0;
    for (size_t i = 0; i < n && ok; ++i) {
        ok = fprintf(f, "%s\n%c\n%.*g\n%s\n", a[i].ten, a[i].mon,
                     DBL_DECIMAL_DIG, a[i].diem, a[i].cauLacBo) >= 0;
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
    VanDongVien *a;
    size_t n;
    if (!docDanhSach("input.txt", &a, &n)) {
        return EXIT_FAILURE;
    }
    sapXepTheoMon(a, n);
    inDiemThapNhat(a, n);

    int ok = ghiDanhSach("output.txt", a, n);
    free(a);
    if (!ok) {
        return EXIT_FAILURE;
    }
    puts("Da ghi danh sach theo mon vao output.txt.");
    return EXIT_SUCCESS;
}
