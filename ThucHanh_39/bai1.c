#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

double giaTri(double *a, int n, double x) {
    double s = 0;
    for (int i = n; i >= 0; i--) s = s*x + a[i];
    return s;
}

double *docDaThuc(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    if (fscanf(f, "%d", n) != 1 || *n < 0) { fclose(f); return NULL; }
    double *a = malloc(((size_t)*n+1) * sizeof(double));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i <= *n; i++)
        if (fscanf(f, "%lf", &a[i]) != 1) {
            fclose(f); free(a); return NULL;
        }
    fclose(f);
    return a;
}

double *tongDaThuc(double *a, int n, double *b, int m, int *k) {
    *k = n > m ? n : m;
    double *c = calloc((size_t)*k+1, sizeof(double));
    if (!c) return NULL;
    for (int i = 0; i <= n; i++) c[i] += a[i];
    for (int i = 0; i <= m; i++) c[i] += b[i];
    while (*k > 0 && c[*k] == 0) --*k;
    return c;
}

void inHeSo(const char *ten, double *a, int n) {
    printf("%s:", ten);
    for (int i = 0; i <= n; i++) printf(" %g", a[i]);
    putchar('\n');
}

int main(void) {
    int n, m, k; double d1, d2;
    double *a = docDaThuc("dathuc_P.txt", &n);
    double *b = docDaThuc("dathuc_Q.txt", &m);
    if (!a || !b) { free(a); free(b); return 1; }
    inHeSo("He so P(x)", a, n);
    inHeSo("He so Q(x)", b, m);
    printf("Nhap d1 va d2: ");
    if (scanf("%lf%lf", &d1, &d2) != 2) { free(a); free(b); return 1; }
    printf("P(%g) + Q(%g) = %g\n", d1, d2, giaTri(a,n,d1)+giaTri(b,m,d2));
    double *c = tongDaThuc(a,n,b,m,&k);
    if (c) inHeSo("He so P(x) + Q(x)", c, k);
    free(a); free(b);
    if (!c) return 1;
    free(c);
    return 0;
}

