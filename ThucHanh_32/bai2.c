#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char MNV[64];
    char HT[256];
    double LUONG;
    char PHONG;
} NhanVien;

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
        (uintmax_t)soLuong > SIZE_MAX / sizeof(NhanVien)) {
        return 0;
    }
    *n = (size_t)soLuong;
    return 1;
}

/* Ba dong cua moi nhan vien: ma, ho ten, luong va ma phong. */
int docNhanVien(FILE *f, NhanVien *v) {
    char dong[128], du;
    return docDong(f, v->MNV, sizeof v->MNV) &&
           docDong(f, v->HT, sizeof v->HT) &&
           docDong(f, dong, sizeof dong) &&
           sscanf(dong, "%lf %c %c", &v->LUONG, &v->PHONG, &du) == 2 &&
           isfinite(v->LUONG) && v->LUONG >= 0 &&
           v->PHONG >= 'A' && v->PHONG <= 'C';
}

int docDanhSach(const char *tenTep, NhanVien **danhSach, size_t *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }
    if (!docSoLuong(f, n)) {
        fprintf(stderr, "So nhan vien khong hop le.\n");
        fclose(f);
        return 0;
    }

    NhanVien *a = NULL;
    if (*n > 0) {
        a = malloc(*n * sizeof *a);
        if (a == NULL) {
            fprintf(stderr, "Khong du bo nho de doc danh sach nhan vien.\n");
            fclose(f);
            return 0;
        }
    }
    for (size_t i = 0; i < *n; ++i) {
        if (!docNhanVien(f, &a[i])) {
            fprintf(stderr, "Ban ghi nhan vien thu %zu khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    *danhSach = a;
    return 1;
}

void tinhLuongTrungBinh(const NhanVien *a, size_t n, long double tb[3], size_t dem[3]) {
    for (size_t i = 0; i < n; ++i) {
        int phong = a[i].PHONG - 'A';
        tb[phong] += a[i].LUONG;
        ++dem[phong];
    }
    for (int k = 0; k < 3; ++k) {
        if (dem[k] > 0) {
            tb[k] /= dem[k];
        }
    }
}

void sapXepTheoLuong(NhanVien *a, size_t n) {
    for (size_t i = 1; i < n; ++i) {
        NhanVien v = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1].LUONG > v.LUONG) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = v;
    }
}

void inKetQua(FILE *f, const NhanVien *a, size_t n,
              const long double tb[3], const size_t dem[3]) {
    fprintf(f, "Luong trung binh theo phong:\n");
    int phongTotNhat = -1;
    for (int k = 0; k < 3; ++k) {
        if (dem[k] == 0) {
            fprintf(f, "Phong %c: khong co nhan vien.\n", 'A' + k);
            continue;
        }
        fprintf(f, "Phong %c: %.2Lf (%zu nhan vien)\n", 'A' + k, tb[k], dem[k]);
        if (phongTotNhat < 0 || tb[k] > tb[phongTotNhat]) {
            phongTotNhat = k;
        }
    }
    if (phongTotNhat >= 0) {
        fprintf(f, "Phong co luong trung binh cao nhat:");
        for (int k = 0; k < 3; ++k) {
            if (dem[k] > 0 && tb[k] == tb[phongTotNhat]) {
                fprintf(f, " %c", 'A' + k);
            }
        }
        fprintf(f, " (%.2Lf)\n", tb[phongTotNhat]);
    }

    fprintf(f, "\nDanh sach %zu nhan vien theo luong tang dan:\n", n);
    for (size_t i = 0; i < n; ++i) {
        fprintf(f, "%zu. %s | %s | Luong: %.2f | Phong: %c\n", i + 1,
                a[i].MNV, a[i].HT, a[i].LUONG, a[i].PHONG);
    }
}

int main(void) {
    NhanVien *a;
    size_t n;
    if (!docDanhSach("input.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    long double tb[3] = {0};
    size_t dem[3] = {0};
    tinhLuongTrungBinh(a, n, tb, dem);
    sapXepTheoLuong(a, n);
    inKetQua(stdout, a, n, tb, dem);

    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        perror("output.txt");
        free(a);
        return EXIT_FAILURE;
    }
    inKetQua(out, a, n, tb, dem);
    int loiGhi = ferror(out);
    if (fclose(out) != 0 || loiGhi) {
        fprintf(stderr, "Loi khi ghi output.txt.\n");
        free(a);
        return EXIT_FAILURE;
    }
    free(a);
    return EXIT_SUCCESS;
}
