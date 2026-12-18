#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char TenChuHo[30];
    int SoThanhVien;
    int SoPhong;
} HoDan;

int docSoNguyen(FILE *f, int *x) {
    char dong[128], *cuoi;
    if (fgets(dong, sizeof dong, f) == NULL ||
        (strchr(dong, '\n') == NULL && !feof(f))) {
        return 0;
    }

    errno = 0;
    long giaTri = strtol(dong, &cuoi, 10);
    if (cuoi == dong || errno == ERANGE || giaTri < 0 || giaTri > INT_MAX ||
        cuoi[strspn(cuoi, " \t\r\n\v\f")] != '\0') {
        return 0;
    }
    *x = (int)giaTri;
    return 1;
}

/* Moi ho gom ba dong; doc lien tiep den het tep. */
int docDanhSach(const char *tenTep, HoDan **danhSach, size_t *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    HoDan *a = NULL;
    size_t soHo = 0, sucChua = 0;
    char ten[128];
    while (fgets(ten, sizeof ten, f) != NULL) {
        ten[strcspn(ten, "\r\n")] = '\0';
        HoDan ho = {{0}, 0, 0};
        if (ten[0] == '\0' || strlen(ten) >= sizeof ho.TenChuHo ||
            !docSoNguyen(f, &ho.SoThanhVien) || !docSoNguyen(f, &ho.SoPhong)) {
            fprintf(stderr, "Ban ghi ho dan thu %zu khong hop le.\n", soHo + 1);
            fclose(f);
            free(a);
            return 0;
        }
        strcpy(ho.TenChuHo, ten);

        if (soHo == sucChua) {
            size_t moi = sucChua == 0 ? 8 : sucChua * 2;
            HoDan *p = NULL;
            if (moi > sucChua && moi <= SIZE_MAX / sizeof *a) {
                p = realloc(a, moi * sizeof *a);
            }
            if (p == NULL) {
                fprintf(stderr, "Khong du bo nho de doc danh sach ho dan.\n");
                fclose(f);
                free(a);
                return 0;
            }
            a = p;
            sucChua = moi;
        }
        a[soHo++] = ho;
    }

    int loiDoc = ferror(f);
    fclose(f);
    if (loiDoc) {
        fprintf(stderr, "Loi khi doc %s.\n", tenTep);
        free(a);
        return 0;
    }
    *danhSach = a;
    *n = soHo;
    return 1;
}

void inHoLe(const HoDan *a, size_t n) {
    puts("Cac ho co so thanh vien le:");
    size_t dem = 0;
    for (size_t i = 0; i < n; ++i) {
        if (a[i].SoThanhVien % 2 != 0) {
            printf("%s | So thanh vien: %d | So phong: %d\n",
                   a[i].TenChuHo, a[i].SoThanhVien, a[i].SoPhong);
            ++dem;
        }
    }
    if (dem == 0) {
        puts("Khong co ho nao co so thanh vien le.");
    }
}

int tinhTyLeNguoiTrenPhong(const HoDan *a, size_t n, double *tyLe) {
    double tongNguoi = 0, tongPhong = 0;
    for (size_t i = 0; i < n; ++i) {
        tongNguoi += a[i].SoThanhVien;
        tongPhong += a[i].SoPhong;
    }
    if (tongPhong == 0) {
        return 0;
    }
    *tyLe = tongNguoi / tongPhong;
    return 1;
}

int ghiHoDongNguoi(const char *tenTep, const HoDan *a, size_t n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = 1;
    for (size_t i = 0; i < n && ok; ++i) {
        if (a[i].SoThanhVien >= 4) {
            ok = fprintf(f, "%s\n%d\n%d\n", a[i].TenChuHo,
                         a[i].SoThanhVien, a[i].SoPhong) >= 0;
        }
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
    HoDan *a;
    size_t n;
    if (!docDanhSach("ChungCu.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    inHoLe(a, n);
    double tyLe;
    if (tinhTyLeNguoiTrenPhong(a, n, &tyLe)) {
        printf("Ty le tong so nguoi / tong so phong: %.4f nguoi/phong\n", tyLe);
    } else {
        puts("Tong so phong bang 0, khong tinh duoc ty le.");
    }

    int ok = ghiHoDongNguoi("DongNguoi.txt", a, n);
    free(a);
    if (!ok) {
        return EXIT_FAILURE;
    }
    puts("Da ghi cac ho co it nhat 4 nguoi vao DongNguoi.txt.");
    return EXIT_SUCCESS;
}
