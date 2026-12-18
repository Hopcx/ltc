/* Bai 1-1: Da thuc P(x), Q(x) doc tu tep */
#include <stdio.h>
#include <stdlib.h>

double *docDaThuc(FILE *f, int n) {
    double *a = (double *)malloc((n + 1) * sizeof(double));
    for (int i = 0; i <= n; i++) fscanf(f, "%lf", &a[i]);
    return a;
}

void inDaThuc(const char *ten, double *a, int n) {
    printf("%s(x) = ", ten);
    int first = 1;
    for (int i = 0; i <= n; i++) {
        if (a[i] == 0 && !(i == n && first)) continue;
        double h = a[i];
        if (first) printf("%g", h);
        else printf(" %c %g", h < 0 ? '-' : '+', h < 0 ? -h : h);
        first = 0;
        if (i == 1) printf("x");
        else if (i > 1) printf("x^%d", i);
    }
    printf("\n");
}

double giaTri(double *a, int n, double x) { /* Horner */
    double s = 0;
    for (int i = n; i >= 0; i--) s = s * x + a[i];
    return s;
}

double *daThucHieu(double *a, int n, double *b, int m, int *k) {
    *k = n > m ? n : m;
    double *c = (double *)calloc(*k + 1, sizeof(double));
    for (int i = 0; i <= n; i++) c[i] += a[i];
    for (int i = 0; i <= m; i++) c[i] -= b[i];
    return c;
}

int main(void) {
    char ten[256];
    int n, m;
    printf("Nhap ten tep: ");
    scanf("%255s", ten);
    FILE *f = fopen(ten, "r");
    if (!f) { printf("Khong mo duoc tep %s\n", ten); return 1; }
    fscanf(f, "%d %d", &n, &m);
    double *a = docDaThuc(f, n), *b = docDaThuc(f, m);
    fclose(f);

    inDaThuc("P", a, n);
    inDaThuc("Q", b, m);

    double d1, d2;
    printf("Nhap d1, d2: ");
    scanf("%lf %lf", &d1, &d2);
    double p = giaTri(a, n, d1), q = giaTri(b, m, d2);
    printf("P(%g) = %g, Q(%g) = %g\n", d1, p, d2, q);
    if (q == 0) printf("Q(d2) = 0 nen khong tinh duoc S\n");
    else printf("S = P(d1)/Q(d2) = %g\n", p / q);

    int k;
    double *c = daThucHieu(a, n, b, m, &k);
    printf("He so cua P(x) - Q(x):");
    for (int i = 0; i <= k; i++) printf(" %g", c[i]);
    printf("\n");
    inDaThuc("P-Q", c, k);
    free(a); free(b); free(c);
    return 0;
}
