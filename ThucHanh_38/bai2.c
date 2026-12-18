#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char HoTen[50];
    char Benh;
    int Tuoi;
} BenhNhan;

int docDong(FILE *f, char *s, int kichThuoc) {
    if (fgets(s, kichThuoc, f) == NULL) {
        return 0;
    }
    if (strchr(s, '\n') == NULL && !feof(f)) {
        return -1;
    }
    s[strcspn(s, "\r\n")] = '\0';
    return 1;
}

int docTuoi(FILE *f, int *tuoi) {
    char dong[64], *cuoi;
    if (docDong(f, dong, sizeof dong) != 1) {
        return 0;
    }

    errno = 0;
    long giaTri = strtol(dong, &cuoi, 10);
    if (cuoi == dong || errno == ERANGE || giaTri < 0 || giaTri > INT_MAX ||
        cuoi[strspn(cuoi, " \t\v\f")] != '\0') {
        return 0;
    }
    *tuoi = (int)giaTri;
    return 1;
}

/* Moi ban ghi gom ba dong: ho ten, loai benh, tuoi. Doc den het tep. */
int docDanhSach(const char *tenTep, BenhNhan **danhSach, size_t *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    BenhNhan *a = NULL;
    size_t soNguoi = 0, sucChua = 0;
    char ten[128];
    int trangThai;
    while ((trangThai = docDong(f, ten, sizeof ten)) != 0) {
        BenhNhan bn = {{0}, 0, 0};
        char dongBenh[16], du;
        if (trangThai < 0 || ten[0] == '\0' || strlen(ten) >= sizeof bn.HoTen ||
            docDong(f, dongBenh, sizeof dongBenh) != 1 ||
            sscanf(dongBenh, " %c %c", &bn.Benh, &du) != 1 ||
            strchr("ABC", bn.Benh) == NULL || !docTuoi(f, &bn.Tuoi)) {
            fprintf(stderr, "Ban ghi benh nhan thu %zu khong hop le.\n", soNguoi + 1);
            free(a);
            fclose(f);
            return 0;
        }
        strcpy(bn.HoTen, ten);

        if (soNguoi == sucChua) {
            size_t moi = sucChua == 0 ? 8 : sucChua * 2;
            BenhNhan *p = NULL;
            if (moi > sucChua && moi <= SIZE_MAX / sizeof *a) {
                p = realloc(a, moi * sizeof *a);
            }
            if (p == NULL) {
                fprintf(stderr, "Khong du bo nho de doc danh sach benh nhan.\n");
                free(a);
                fclose(f);
                return 0;
            }
            a = p;
            sucChua = moi;
        }
        a[soNguoi++] = bn;
    }

    int loiDoc = ferror(f);
    fclose(f);
    if (loiDoc) {
        fprintf(stderr, "Loi khi doc %s.\n", tenTep);
        free(a);
        return 0;
    }
    *danhSach = a;
    *n = soNguoi;
    return 1;
}

void inDanhSach(const BenhNhan *a, size_t n) {
    printf("Danh sach %zu benh nhan:\n", n);
    for (size_t i = 0; i < n; ++i) {
        printf("%s | Viem gan %c | %d tuoi\n", a[i].HoTen, a[i].Benh, a[i].Tuoi);
    }
}

int ghiTheoBenh(const char *tenTep, const BenhNhan *a, size_t n, char benh) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = 1;
    for (size_t i = 0; i < n && ok; ++i) {
        if (a[i].Benh == benh) {
            ok = fprintf(f, "%s\n%c\n%d\n", a[i].HoTen, a[i].Benh, a[i].Tuoi) >= 0;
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

int tuoiTrungBinhAB(const BenhNhan *a, size_t n, double *trungBinh) {
    double tong = 0;
    size_t dem = 0;
    for (size_t i = 0; i < n; ++i) {
        if (a[i].Benh == 'A' || a[i].Benh == 'B') {
            tong += a[i].Tuoi;
            ++dem;
        }
    }
    if (dem == 0) {
        return 0;
    }
    *trungBinh = tong / dem;
    return 1;
}

int main(void) {
    BenhNhan *a;
    size_t n;
    if (!docDanhSach("BenhNhan.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    inDanhSach(a, n);
    int okA = ghiTheoBenh("BenhA.txt", a, n, 'A');
    int okB = ghiTheoBenh("BenhB.txt", a, n, 'B');
    int okC = ghiTheoBenh("BenhC.txt", a, n, 'C');

    double trungBinh;
    if (tuoiTrungBinhAB(a, n, &trungBinh)) {
        printf("Tuoi trung binh cua nhom A hoac B: %.2f\n", trungBinh);
    } else {
        puts("Khong co benh nhan nhom A hoac B de tinh tuoi trung binh.");
    }
    free(a);
    return okA && okB && okC ? EXIT_SUCCESS : EXIT_FAILURE;
}
