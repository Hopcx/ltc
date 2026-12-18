#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Luu ma tran theo hang: a[i*n + j] la phan tu o hang i, cot j. */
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
            fprintf(stderr, "Thieu hoac sai phan tu o hang %zu, cot %zu.\n",
                    k / (size_t)*n + 1, k % (size_t)*n + 1);
            free(a);
            fclose(f);
            return NULL;
        }
    }
    fclose(f);
    return a;
}

int tichPhanTuLe(const int *a, size_t soPhanTu, long long *tich) {
    *tich = 1;
    for (size_t k = 0; k < soPhanTu; ++k) {
        long long x = a[k];
        if (x % 2 == 0) {
            continue;
        }

        /* Kiem tra gioi han truoc khi nhan hai so khac 0. */
        if (x > 0) {
            if (*tich > LLONG_MAX / x || *tich < LLONG_MIN / x) {
                return 0;
            }
        } else if ((*tich > 0 && x < LLONG_MIN / *tich) ||
                   (*tich < 0 && *tich < LLONG_MAX / x)) {
            return 0;
        }
        *tich *= x;
    }
    return 1;
}

/* Tra ve soPhanTu neu ma tran khong co phan tu le. */
size_t timLeNhoNhat(const int *a, size_t soPhanTu) {
    size_t viTri = soPhanTu;
    for (size_t k = 0; k < soPhanTu; ++k) {
        if (a[k] % 2 != 0 && (viTri == soPhanTu || a[k] < a[viTri])) {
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
    size_t viTri = timLeNhoNhat(a, soPhanTu);
    if (viTri == soPhanTu) {
        puts("Ma tran khong co phan tu le.");
    } else {
        long long tich;
        if (tichPhanTuLe(a, soPhanTu, &tich)) {
            printf("Tich cac phan tu le: %lld\n", tich);
        } else {
            puts("Tich cac phan tu le vuot gioi han cua long long.");
        }
        printf("Phan tu le nho nhat: %d, hang %zu, cot %zu (dem tu 1).\n",
               a[viTri], viTri / (size_t)n + 1, viTri % (size_t)n + 1);
    }

    free(a);
    return EXIT_SUCCESS;
}
