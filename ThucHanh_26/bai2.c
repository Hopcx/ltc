#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char hoTen[256];
    double diem;
    char truong;
} ThiSinh;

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
        (uintmax_t)soLuong > SIZE_MAX / sizeof(ThiSinh)) {
        return 0;
    }
    *n = (size_t)soLuong;
    return 1;
}

int docThiSinh(FILE *f, ThiSinh *t) {
    char diem[64], truong[16], du;
    return docDong(f, t->hoTen, sizeof t->hoTen) &&
           docDong(f, diem, sizeof diem) &&
           sscanf(diem, "%lf %c", &t->diem, &du) == 1 && isfinite(t->diem) &&
           docDong(f, truong, sizeof truong) &&
           sscanf(truong, " %c %c", &t->truong, &du) == 1 &&
           t->truong >= 'A' && t->truong <= 'C';
}

int docDanhSach(const char *tenTep, ThiSinh **danhSach, size_t *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }
    if (!docSoLuong(f, n)) {
        fprintf(stderr, "So thi sinh khong hop le.\n");
        fclose(f);
        return 0;
    }

    ThiSinh *a = NULL;
    if (*n > 0) {
        a = malloc(*n * sizeof *a);
        if (a == NULL) {
            fprintf(stderr, "Khong du bo nho de doc danh sach.\n");
            fclose(f);
            return 0;
        }
    }
    for (size_t i = 0; i < *n; ++i) {
        if (!docThiSinh(f, &a[i])) {
            fprintf(stderr, "Ban ghi thi sinh thu %zu khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    *danhSach = a;
    return 1;
}

void tinhTongDiem(const ThiSinh *a, size_t n, double tong[3]) {
    for (size_t i = 0; i < n; ++i) {
        tong[a[i].truong - 'A'] += a[i].diem;
    }
}

/* Chen chi so ung vien vao top, giu thu tu nhap neu bang diem. */
void timTop3(const ThiSinh *a, size_t n, size_t top[3]) {
    for (size_t k = 0; k < 3; ++k) {
        top[k] = n;
    }
    for (size_t i = 0; i < n; ++i) {
        for (size_t k = 0; k < 3; ++k) {
            if (top[k] == n || a[i].diem > a[top[k]].diem) {
                for (size_t j = 2; j > k; --j) {
                    top[j] = top[j - 1];
                }
                top[k] = i;
                break;
            }
        }
    }
}

void inThiSinh(FILE *out, size_t stt, const ThiSinh *t) {
    fprintf(out, "%zu. %s | Diem: %g | Truong: %c\n",
            stt, t->hoTen, t->diem, t->truong);
}

void inKetQua(FILE *out, const ThiSinh *a, size_t n,
              const double tong[3], const size_t top[3]) {
    fprintf(out, "Danh sach %zu thi sinh:\n", n);
    for (size_t i = 0; i < n; ++i) {
        inThiSinh(out, i + 1, &a[i]);
    }

    double lonNhat = tong[0];
    fprintf(out, "\nTong diem cac truong:\n");
    for (int k = 0; k < 3; ++k) {
        fprintf(out, "Truong %c: %g\n", 'A' + k, tong[k]);
        if (tong[k] > lonNhat) {
            lonNhat = tong[k];
        }
    }
    if (n == 0) {
        fprintf(out, "Khong co thi sinh du thi.\n");
        return;
    }
    fprintf(out, "Truong co tong diem lon nhat:");
    for (int k = 0; k < 3; ++k) {
        if (tong[k] == lonNhat) {
            fprintf(out, " %c", 'A' + k);
        }
    }
    fprintf(out, " (%g diem)\n", lonNhat);

    size_t soTop = n < 3 ? n : 3;
    fprintf(out, "\n%zu thi sinh co diem cao nhat:\n", soTop);
    for (size_t k = 0; k < soTop; ++k) {
        inThiSinh(out, k + 1, &a[top[k]]);
    }
}

int main(void) {
    ThiSinh *a;
    size_t n;
    if (!docDanhSach("input.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    double tong[3] = {0};
    size_t top[3];
    tinhTongDiem(a, n, tong);
    timTop3(a, n, top);
    inKetQua(stdout, a, n, tong, top);

    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        perror("output.txt");
        free(a);
        return EXIT_FAILURE;
    }
    inKetQua(out, a, n, tong, top);
    int loiGhi = ferror(out);
    if (fclose(out) != 0 || loiGhi) {
        fprintf(stderr, "Loi khi ghi output.txt.\n");
        free(a);
        return EXIT_FAILURE;
    }
    free(a);
    return EXIT_SUCCESS;
}
