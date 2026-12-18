#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

double giaTri(double *a, int n, double x) {
    double s = 0;
    for (int i = n; i >= 0; i--) s = s*x + a[i];
    return s;
}

/* Tep khong co bac: dem he so, quay lai dau va doc. */
double *docDaThuc(FILE *f, int *n) {
    int d = 0, r; double x;
    while ((r = fscanf(f, "%lf", &x)) == 1 && isfinite(x)) d++;
    if (r != EOF || d == 0 || ferror(f)) return NULL;
    rewind(f);
    double *a = malloc(d * sizeof(double));
    if (!a) return NULL;
    for (int i = 0; i < d; i++)
        if (fscanf(f, "%lf", &a[i]) != 1) { free(a); return NULL; }
    *n = d-1;
    return a;
}

void inDaoHam(double *a, int n) {
    printf("He so 2025 + P'(x): %g", 2025.0 + (n > 0 ? a[1] : 0));
    while (n > 1 && a[n] == 0) n--;
    for (int i = 2; i <= n; i++) printf(" %g", i*a[i]);
    putchar('\n');
}

int main(void) {
    char ten[256]; int n; double d1, d2;
    printf("Nhap ten tep he so: ");
    if (!fgets(ten, sizeof ten, stdin)) return 1;
    ten[strcspn(ten, "\r\n")] = 0;
    FILE *f = fopen(ten, "r");
    if (!f) return 1;
    double *a = docDaThuc(f, &n);
    fclose(f);
    if (!a) return 1;
    printf("He so P(x):");
    for (int i = 0; i <= n; i++) printf(" %g", a[i]);
    printf("\nNhap d1 va d2: ");
    if (scanf("%lf%lf", &d1, &d2) != 2 || !isfinite(d1) || !isfinite(d2)) {
        free(a); return 1;
    }
    double p = giaTri(a,n,d1), q = giaTri(a,n,d2);
    if (q == 0) puts("P(d2) = 0, khong tinh duoc P(d1)/P(d2).");
    else printf("P(%g)/P(%g) = %g\n", d1, d2, p/q);
    inDaoHam(a,n);
    free(a);
    return 0;
}

