#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char TenCau[30];
    float TaiTrong;
    int NamXayDung;
} Cau;

/* Moi ban ghi chiem dung ba dong, danh sach ket thuc khi het tep. */
int docDuLieu(const char *tenTep, Cau **danhSach, size_t *soCau) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    Cau *a = NULL;
    size_t n = 0, sucChua = 0;
    char dong[128];
    while (fgets(dong, sizeof dong, f) != NULL) {
        dong[strcspn(dong, "\r\n")] = '\0';
        Cau cau;
        char du;
        if (dong[0] == '\0' || strlen(dong) >= sizeof cau.TenCau) {
            fprintf(stderr, "Ten cau khong hop le o ban ghi %zu.\n", n + 1);
            free(a);
            fclose(f);
            return 0;
        }
        strcpy(cau.TenCau, dong);
        if (!fgets(dong, sizeof dong, f) ||
            sscanf(dong, "%f %c", &cau.TaiTrong, &du) != 1 ||
            !isfinite(cau.TaiTrong)) {
            fprintf(stderr, "Tai trong khong hop le o ban ghi %zu.\n", n + 1);
            free(a);
            fclose(f);
            return 0;
        }
        if (!fgets(dong, sizeof dong, f) ||
            sscanf(dong, "%d %c", &cau.NamXayDung, &du) != 1) {
            fprintf(stderr, "Nam xay dung khong hop le o ban ghi %zu.\n", n + 1);
            free(a);
            fclose(f);
            return 0;
        }

        if (n == sucChua) {
            size_t sucChuaMoi = sucChua == 0 ? 8 : sucChua * 2;
            Cau *moi = NULL;
            if (sucChuaMoi > sucChua && sucChuaMoi <= SIZE_MAX / sizeof *a) {
                moi = realloc(a, sucChuaMoi * sizeof *a);
            }
            if (moi == NULL) {
                fprintf(stderr, "Khong du bo nho de doc danh sach cau.\n");
                free(a);
                fclose(f);
                return 0;
            }
            a = moi;
            sucChua = sucChuaMoi;
        }
        a[n++] = cau;
    }

    int loiDoc = ferror(f);
    fclose(f);
    if (loiDoc) {
        fprintf(stderr, "Loi khi doc %s.\n", tenTep);
        free(a);
        return 0;
    }
    *danhSach = a;
    *soCau = n;
    return 1;
}

void inThongTin(Cau cau) {
    printf("%s | Tai trong: %g | Nam xay dung: %d\n",
           cau.TenCau, (double)cau.TaiTrong, cau.NamXayDung);
}

int ghiCauNhoNhat(const char *tenTep, const Cau *a, size_t n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    size_t chiSo[5];
    size_t top = n < 5 ? n : 5;
    /* Moi luot lay cau co tai trong nho nhat chua duoc chon. */
    for (size_t i = 0; i < top; ++i) {
        size_t min = n;
        for (size_t j = 0; j < n; ++j) {
            size_t k = 0;
            while (k < i && chiSo[k] != j) {
                ++k;
            }
            if (k == i && (min == n || a[j].TaiTrong < a[min].TaiTrong)) {
                min = j;
            }
        }
        chiSo[i] = min;
    }

    int ok = 1;
    for (size_t i = 0; i < top; ++i) {
        Cau cau = a[chiSo[i]];
        if (fprintf(f, "%s\n%.*g\n%d\n", cau.TenCau, FLT_DECIMAL_DIG,
                    (double)cau.TaiTrong, cau.NamXayDung) < 0) {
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

void thongKeTruocNam(const Cau *a, size_t n, int nam) {
    size_t dem = 0;
    printf("Cac cau xay dung truoc nam %d:\n", nam);
    for (size_t i = 0; i < n; ++i) {
        if (a[i].NamXayDung < nam) {
            inThongTin(a[i]);
            ++dem;
        }
    }
    printf("Tong so cau: %zu\n", dem);
}

int main(void) {
    Cau *a;
    size_t n;
    if (!docDuLieu("cau1.txt", &a, &n)) {
        return EXIT_FAILURE;
    }

    printf("Danh sach %zu cau:\n", n);
    for (size_t i = 0; i < n; ++i) {
        inThongTin(a[i]);
    }

    if (!ghiCauNhoNhat("cau2.txt", a, n)) {
        free(a);
        return EXIT_FAILURE;
    }
    printf("Da ghi %zu cau co tai trong nho nhat vao cau2.txt.\n", n < 5 ? n : 5);

    int nam;
    printf("Nhap nam t: ");
    if (scanf("%d", &nam) != 1) {
        fprintf(stderr, "Nam phai la mot so nguyen.\n");
        free(a);
        return EXIT_FAILURE;
    }
    thongKeTruocNam(a, n, nam);
    free(a);
    return EXIT_SUCCESS;
}
