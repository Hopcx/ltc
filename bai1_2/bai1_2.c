/* Bai 1-2: Ma tran thuc m*n */
#include <stdio.h>
#include <stdlib.h>

double **docMaTran(FILE *f, int m, int n) {
    double **a = (double **)malloc(m * sizeof(double *));
    for (int i = 0; i < m; i++) {
        a[i] = (double *)malloc(n * sizeof(double));
        for (int j = 0; j < n; j++) fscanf(f, "%lf", &a[i][j]);
    }
    return a;
}

void inMaTran(double **a, int m, int n) {
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) printf("%8.2f", a[i][j]);
        printf("\n");
    }
}

/* Tra ve 0 neu khong co phan tu am */
int trungBinhAm(double **a, int m, int n, double *tb) {
    double s = 0; int d = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] < 0) { s += a[i][j]; d++; }
    if (d == 0) return 0;
    *tb = s / d;
    return 1;
}

/* Am lon nhat = gia tri am gan 0 nhat */
int amLonNhat(double **a, int m, int n, int *hi, int *hj) {
    int found = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (a[i][j] < 0 && (!found || a[i][j] > a[*hi][*hj])) {
                *hi = i; *hj = j; found = 1;
            }
    return found;
}

int main(void) {
    char ten[256]; int m, n;
    printf("Nhap ten tep: ");
    scanf("%255s", ten);
    FILE *f = fopen(ten, "r");
    if (!f) { printf("Khong mo duoc tep %s\n", ten); return 1; }
    fscanf(f, "%d %d", &m, &n);
    double **a = docMaTran(f, m, n);
    fclose(f);
    printf("Ma tran %d x %d:\n", m, n);
    inMaTran(a, m, n);

    double tb;
    if (trungBinhAm(a, m, n, &tb)) printf("Trung binh cong cac phan tu am: %.4f\n", tb);
    else printf("Khong co phan tu am\n");

    int i, j;
    if (amLonNhat(a, m, n, &i, &j))
        printf("Phan tu am lon nhat: %g tai hang %d, cot %d (chi so tu 0: [%d][%d])\n",
               a[i][j], i + 1, j + 1, i, j);
    else printf("Khong co phan tu am\n");

    for (int k = 0; k < m; k++) free(a[k]);
    free(a);
    return 0;
}
