#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int **docMaTran(FILE *f, int m, int n) {
    int **a = malloc(m * sizeof(int *));
    if (!a) return NULL;
    for (int i = 0; i < m; i++) {
        a[i] = malloc(n * sizeof(int));
        if (!a[i]) {
            for (int k = 0; k < i; k++) free(a[k]);
            free(a);
            return NULL;
        }
        for (int j = 0; j < n; j++)
            if (fscanf(f, "%d", &a[i][j]) != 1) {
                for (int k = 0; k <= i; k++) free(a[k]);
                free(a);
                return NULL;
            }
    }
    return a;
}

/* Xet dau truoc de tinh duoc ca tich bang LLONG_MIN. */
int tichCot(int **a, int m, int j, long long *t) {
    int am = 0;
    for (int i = 0; i < m; i++) {
        if (a[i][j] == 0) { *t = 0; return 1; }
        if (a[i][j] < 0) am = !am;
    }
    unsigned long long ghAm = 0ULL - (unsigned long long)LLONG_MIN;
    unsigned long long gh = am ? ghAm : LLONG_MAX, s = 1;
    for (int i = 0; i < m; i++) {
        unsigned long long x = llabs((long long)a[i][j]);
        if (s > gh / x) return 0;
        s *= x;
    }
    *t = am && s == ghAm ? LLONG_MIN : am ? -(long long)s : (long long)s;
    return 1;
}

void inTichCot(int **a, int m, int n) {
    int k = -1, loi = 0; long long min = 0;
    for (int j = 0; j < n; j++) {
        long long t;
        if (!tichCot(a, m, j, &t)) {
            printf("Cot %d: tich vuot gioi han long long.\n", j+1);
            loi = 1;
            continue;
        }
        printf("Cot %d: tich = %lld\n", j+1, t);
        if (k < 0 || t < min) { k = j; min = t; }
    }
    if (loi) puts("Khong xac dinh cot co tich nho nhat vi co tich vuot gioi han.");
    else printf("Cot co tich nho nhat: cot %d (tich = %lld).\n", k+1, min);
}

int main(void) {
    char ten[256]; int m, n;
    printf("Nhap ten tep ma tran: ");
    if (!fgets(ten, sizeof ten, stdin)) return 1;
    ten[strcspn(ten, "\r\n")] = 0;
    FILE *f = fopen(ten, "r");
    if (!f) return 1;
    if (fscanf(f, "%d%d", &m, &n) != 2 || m <= 0 || n <= 0) {
        fclose(f); return 1;
    }
    int **a = docMaTran(f, m, n);
    fclose(f);
    if (!a) return 1;

    inTichCot(a, m, n);

    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
    return 0;
}

