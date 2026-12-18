#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SO_TRUONG = 3, SO_TOP = 3 };

static const char *const maTruong[SO_TRUONG] = {"A1", "A2", "A3"};

typedef struct {
    char hoTen[256];
    double diem;
    int truong;
} ThiSinh;

typedef struct {
    long double tong;
    size_t dem;
} ThongKeTruong;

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
    if (!docDong(f, t->hoTen, sizeof t->hoTen) ||
        !docDong(f, diem, sizeof diem) ||
        sscanf(diem, "%lf %c", &t->diem, &du) != 1 || !isfinite(t->diem) ||
        !docDong(f, truong, sizeof truong)) {
        return 0;
    }
    for (int k = 0; k < SO_TRUONG; ++k) {
        if (strcmp(truong, maTruong[k]) == 0) {
            t->truong = k;
            return 1;
        }
    }
    return 0;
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

void thongKeTheoTruong(const ThiSinh *a, size_t n, ThongKeTruong tk[SO_TRUONG]) {
    for (size_t i = 0; i < n; ++i) {
        int truong = a[i].truong;
        tk[truong].tong += a[i].diem;
        ++tk[truong].dem;
    }
}

/* Chi luu chi so cua ba thi sinh dan dau; bang diem thi uu tien thu tu nhap. */
void timTop3(const ThiSinh *a, size_t n, size_t top[SO_TOP]) {
    for (size_t k = 0; k < SO_TOP; ++k) {
        top[k] = n;
    }
    for (size_t i = 0; i < n; ++i) {
        for (size_t k = 0; k < SO_TOP; ++k) {
            if (top[k] == n || a[i].diem > a[top[k]].diem) {
                for (size_t j = SO_TOP - 1; j > k; --j) {
                    top[j] = top[j - 1];
                }
                top[k] = i;
                break;
            }
        }
    }
}

void inThiSinh(FILE *f, size_t stt, const ThiSinh *t) {
    fprintf(f, "%zu. %s | Diem: %g | Truong: %s\n",
            stt, t->hoTen, t->diem, maTruong[t->truong]);
}

void inKetQua(FILE *f, const ThiSinh *a, size_t n,
              const ThongKeTruong tk[SO_TRUONG], const size_t top[SO_TOP]) {
    fprintf(f, "Danh sach %zu thi sinh:\n", n);
    for (size_t i = 0; i < n; ++i) {
        inThiSinh(f, i + 1, &a[i]);
    }

    fprintf(f, "\nThong ke theo truong:\n");
    int truongTotNhat = -1;
    for (int k = 0; k < SO_TRUONG; ++k) {
        if (tk[k].dem == 0) {
            fprintf(f, "%s: tong diem = 0, khong co thi sinh.\n", maTruong[k]);
            continue;
        }
        fprintf(f, "%s: %zu thi sinh, tong diem = %Lg, diem trung binh = %.2Lf\n",
                maTruong[k], tk[k].dem, tk[k].tong, tk[k].tong / tk[k].dem);
        if (truongTotNhat < 0 || tk[k].tong > tk[truongTotNhat].tong) {
            truongTotNhat = k;
        }
    }
    if (truongTotNhat < 0) {
        return;
    }
    fprintf(f, "Truong co tong diem lon nhat:");
    for (int k = 0; k < SO_TRUONG; ++k) {
        if (tk[k].dem > 0 && tk[k].tong == tk[truongTotNhat].tong) {
            fprintf(f, " %s", maTruong[k]);
        }
    }
    fprintf(f, " (%Lg diem)\n", tk[truongTotNhat].tong);

    size_t soTop = n < SO_TOP ? n : SO_TOP;
    fprintf(f, "\n%zu thi sinh co diem cao nhat:\n", soTop);
    for (size_t k = 0; k < soTop; ++k) {
        inThiSinh(f, k + 1, &a[top[k]]);
    }
}

int main(void) {
    ThiSinh *a;
    size_t n;
    if (!docDanhSach("input.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    ThongKeTruong tk[SO_TRUONG] = {{0, 0}, {0, 0}, {0, 0}};
    size_t top[SO_TOP];
    thongKeTheoTruong(a, n, tk);
    timTop3(a, n, top);
    inKetQua(stdout, a, n, tk, top);

    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        perror("output.txt");
        free(a);
        return EXIT_FAILURE;
    }
    inKetQua(out, a, n, tk, top);
    int loiGhi = ferror(out);
    if (fclose(out) != 0 || loiGhi) {
        fprintf(stderr, "Loi khi ghi output.txt.\n");
        free(a);
        return EXIT_FAILURE;
    }
    free(a);
    return EXIT_SUCCESS;
}
