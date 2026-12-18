#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Luu ma tran theo thu tu hang: a[i * n + j]. */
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

int tichCot(const int *a, int m, int n, int cot, long long *tich) {
    int am = 0;
    for (int i = 0; i < m; ++i) {
        int x = a[(size_t)i * n + cot];
        if (x == 0) {
            *tich = 0;
            return 1;
        }
        if (x < 0) {
            am = !am;
        }
    }

    /* Tinh do lon va kiem tra gioi han truoc moi phep nhan. */
    unsigned long long gioiHanAm = 0ULL - (unsigned long long)LLONG_MIN;
    unsigned long long gioiHan = am ? gioiHanAm : (unsigned long long)LLONG_MAX;
    unsigned long long doLon = 1;
    for (int i = 0; i < m; ++i) {
        int x = a[(size_t)i * n + cot];
        unsigned long long triTuyetDoi = (unsigned long long)x;
        if (x < 0) {
            triTuyetDoi = 0ULL - triTuyetDoi;
        }
        if (doLon > gioiHan / triTuyetDoi) {
            return 0;
        }
        doLon *= triTuyetDoi;
    }

    if (am && doLon == gioiHanAm) {
        *tich = LLONG_MIN;
    } else {
        *tich = am ? -(long long)doLon : (long long)doLon;
    }
    return 1;
}

void inTichVaTimCotNhoNhat(const int *a, int m, int n) {
    long long nhoNhat = 0;
    int cotNhoNhat = -1;
    int vuotGioiHan = 0;
    for (int j = 0; j < n; ++j) {
        long long tich;
        if (!tichCot(a, m, n, j, &tich)) {
            printf("Cot %d: tich vuot gioi han long long.\n", j + 1);
            vuotGioiHan = 1;
            continue;
        }
        printf("Cot %d: tich = %lld\n", j + 1, tich);
        if (cotNhoNhat < 0 || tich < nhoNhat) {
            cotNhoNhat = j;
            nhoNhat = tich;
        }
    }
    if (vuotGioiHan) {
        puts("Khong xac dinh cot co tich nho nhat vi co tich vuot gioi han.");
    } else {
        printf("Cot co tich nho nhat: cot %d (tich = %lld).\n", cotNhoNhat + 1, nhoNhat);
    }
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

    inTichVaTimCotNhoNhat(a, m, n);
    free(a);
    return EXIT_SUCCESS;
}
