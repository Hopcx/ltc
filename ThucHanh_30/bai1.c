#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Ma tran duoc luu theo thu tu hang. */
int *docMaTran(const char *tenTep, int *m, int *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return NULL;
    }
    if (fscanf(f, "%d %d", m, n) != 2 || *m <= 0 || *n <= 0 ||
        (size_t)*m > SIZE_MAX / sizeof(int) / (size_t)*n) {
        fprintf(stderr, "Kich thuoc ma tran khong hop le.\n");
        fclose(f);
        return NULL;
    }

    size_t soPhanTu = (size_t)*m * (size_t)*n;
    int *a = malloc(soPhanTu * sizeof *a);
    if (a == NULL) {
        fprintf(stderr, "Khong du bo nho de doc ma tran.\n");
        fclose(f);
        return NULL;
    }
    for (size_t k = 0; k < soPhanTu; ++k) {
        if (fscanf(f, "%d", &a[k]) != 1) {
            fprintf(stderr, "Thieu hoac sai phan tu tai hang %zu, cot %zu.\n",
                    k / (size_t)*n + 1, k % (size_t)*n + 1);
            free(a);
            fclose(f);
            return NULL;
        }
    }
    fclose(f);
    return a;
}

int tongPhanTuChan(const int *a, size_t soPhanTu, long long *tong) {
    *tong = 0;
    for (size_t k = 0; k < soPhanTu; ++k) {
        long long x = a[k];
        if (x % 2 != 0) {
            continue;
        }
        if ((x > 0 && *tong > LLONG_MAX - x) || (x < 0 && *tong < LLONG_MIN - x)) {
            return 0;
        }
        *tong += x;
    }
    return 1;
}

size_t timChanNhoNhat(const int *a, size_t soPhanTu) {
    size_t viTri = soPhanTu;
    for (size_t k = 0; k < soPhanTu; ++k) {
        if (a[k] % 2 == 0 && (viTri == soPhanTu || a[k] < a[viTri])) {
            viTri = k;
        }
    }
    return viTri;
}

int main(void) {
    char tenTep[512];
    printf("Nhap ten tep ma tran: ");
    if (fgets(tenTep, sizeof tenTep, stdin) == NULL ||
        (strchr(tenTep, '\n') == NULL && !feof(stdin))) {
        fprintf(stderr, "Ten tep khong hop le.\n");
        return EXIT_FAILURE;
    }
    tenTep[strcspn(tenTep, "\r\n")] = '\0';

    int m, n;
    int *a = docMaTran(tenTep, &m, &n);
    if (a == NULL) {
        return EXIT_FAILURE;
    }

    size_t soPhanTu = (size_t)m * (size_t)n;
    long long tong;
    if (tongPhanTuChan(a, soPhanTu, &tong)) {
        printf("Tong cac phan tu chan: %lld\n", tong);
    } else {
        puts("Tong cac phan tu chan vuot gioi han long long.");
    }

    size_t viTri = timChanNhoNhat(a, soPhanTu);
    if (viTri == soPhanTu) {
        puts("Ma tran khong co phan tu chan.");
    } else {
        printf("Phan tu chan nho nhat: %d, hang %zu, cot %zu (dem tu 1).\n",
               a[viTri], viTri / (size_t)n + 1, viTri % (size_t)n + 1);
    }
    free(a);
    return EXIT_SUCCESS;
}
