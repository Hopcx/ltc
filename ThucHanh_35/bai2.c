#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char HoTen[50];
    float ChieuCao;
    float CanNang;
} VanDongVien;

int docSoThuc(FILE *f, float *x) {
    char dong[128], du;
    return fgets(dong, sizeof dong, f) != NULL &&
           (strchr(dong, '\n') != NULL || feof(f)) &&
           sscanf(dong, "%f %c", x, &du) == 1 && isfinite(*x);
}

/* Moi van dong vien gom ba dong: ho ten, chieu cao va can nang. */
int docDanhSach(const char *tenTep, VanDongVien **danhSach, size_t *soLuong) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    VanDongVien *a = NULL;
    size_t n = 0, sucChua = 0;
    char ten[128];
    while (fgets(ten, sizeof ten, f) != NULL) {
        ten[strcspn(ten, "\r\n")] = '\0';
        VanDongVien vdv = {{0}, 0, 0};
        if (ten[0] == '\0' || strlen(ten) >= sizeof vdv.HoTen ||
            !docSoThuc(f, &vdv.ChieuCao) || !docSoThuc(f, &vdv.CanNang)) {
            fprintf(stderr, "Ban ghi van dong vien thu %zu khong hop le.\n", n + 1);
            fclose(f);
            free(a);
            return 0;
        }
        strcpy(vdv.HoTen, ten);

        if (n == sucChua) {
            size_t moi = sucChua == 0 ? 8 : sucChua * 2;
            VanDongVien *p = NULL;
            if (moi > sucChua && moi <= SIZE_MAX / sizeof *a) {
                p = realloc(a, moi * sizeof *a);
            }
            if (p == NULL) {
                fprintf(stderr, "Khong du bo nho de doc danh sach.\n");
                fclose(f);
                free(a);
                return 0;
            }
            a = p;
            sucChua = moi;
        }
        a[n++] = vdv;
    }

    int loiDoc = ferror(f);
    fclose(f);
    if (loiDoc) {
        fprintf(stderr, "Loi khi doc %s.\n", tenTep);
        free(a);
        return 0;
    }
    *danhSach = a;
    *soLuong = n;
    return 1;
}

int inVanDongVien(FILE *f, const VanDongVien *vdv) {
    return fprintf(f, "%s | Chieu cao: %g | Can nang: %g kg\n",
                   vdv->HoTen, vdv->ChieuCao, vdv->CanNang) >= 0;
}

int ghiCauThuTren60Kg(const char *tenTep, const VanDongVien *a, size_t n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = 1;
    for (size_t i = 0; i < n; ++i) {
        if (a[i].CanNang > 60.0f && !inVanDongVien(f, &a[i])) {
            ok = 0;
            break;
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

double chieuCaoTrungBinh(const VanDongVien *a, size_t n) {
    double tong = 0;
    for (size_t i = 0; i < n; ++i) {
        tong += a[i].ChieuCao;
    }
    return tong / n;
}

int main(void) {
    VanDongVien *a;
    size_t n;
    if (!docDanhSach("Bongchuyen.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    printf("Danh sach %zu cau thu:\n", n);
    for (size_t i = 0; i < n; ++i) {
        inVanDongVien(stdout, &a[i]);
    }

    if (!ghiCauThuTren60Kg("Bongchuyen.out", a, n)) {
        free(a);
        return EXIT_FAILURE;
    }
    puts("Da ghi cac cau thu tren 60 kg vao Bongchuyen.out.");

    if (n > 0) {
        printf("Chieu cao trung binh: %.4f\n", chieuCaoTrungBinh(a, n));
    } else {
        puts("Danh sach rong, khong tinh duoc chieu cao trung binh.");
    }
    free(a);
    return EXIT_SUCCESS;
}
