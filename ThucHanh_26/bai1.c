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

/* Kiem tra tran truoc khi nhan. */
int nhan(long long *t, int x) {
    if (x > 0 && (*t > LLONG_MAX / x || *t < LLONG_MIN / x)) return 0;
    if (x < 0 && ((*t > 0 && x < LLONG_MIN / *t) ||
                  (*t < 0 && *t < LLONG_MAX / x))) return 0;
    *t *= x;
    return 1;
}

int tichLe(int **a, int m, int n, long long *t) {
    *t = 1;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] % 2 != 0 && !nhan(t, a[i][j])) return 0;
    return 1;
}

int minLe(int **a, int m, int n, int *hi, int *hj) {
    int co = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] % 2 != 0 && (!co || a[i][j] < a[*hi][*hj])) {
                *hi = i; *hj = j; co = 1;
            }
    return co;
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

    int i, j; long long t;
    if (minLe(a, m, n, &i, &j)) {
        if (tichLe(a, m, n, &t)) printf("Tich cac phan tu le: %lld\n", t);
        else puts("Tich cac phan tu le vuot gioi han long long.");
        printf("Phan tu le nho nhat: %d, hang %d, cot %d (dem tu 1).\n", a[i][j], i+1, j+1);
    } else puts("Ma tran khong co phan tu le.");

    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
    return 0;
}

