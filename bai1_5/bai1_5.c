/* Bai 1-5: Ma tran thuc m*n - tich/tong hang, dem so duong */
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

double tichHang(double *r, int n) { double t = 1; for (int j = 0; j < n; j++) t *= r[j]; return t; }
double tongHang(double *r, int n) { double s = 0; for (int j = 0; j < n; j++) s += r[j]; return s; }

int demDuong(double **a, int m, int n) {
    int d = 0;
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) if (a[i][j] > 0) d++;
    return d;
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

    int kMin = 0;
    printf("Tich va tong tung hang:\n");
    for (int i = 0; i < m; i++) {
        printf("  Hang %d: tich = %g, tong = %g\n", i + 1, tichHang(a[i], n), tongHang(a[i], n));
        if (tongHang(a[i], n) < tongHang(a[kMin], n)) kMin = i;
    }
    printf("Hang co tong nho nhat: hang %d (tong = %g)\n", kMin + 1, tongHang(a[kMin], n));

    int kMinT = 0;
    for (int i = 1; i < m; i++) if (tichHang(a[i], n) < tichHang(a[kMinT], n)) kMinT = i;
    printf("(Hang co tich nho nhat: hang %d, tich = %g)\n", kMinT + 1, tichHang(a[kMinT], n));

    printf("So phan tu duong: %d\n", demDuong(a, m, n));
    for (int i = 0; i < m; i++) free(a[i]);
    free(a);
    return 0;
}
