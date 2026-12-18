#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>

typedef struct { double x, y; } Diem;

Diem *docDiem(FILE *f, int *n) {
    if (fscanf(f, "%d", n) != 1 || *n < 0) return NULL;
    Diem *a = malloc((*n ? *n : 1) * sizeof(Diem));
    if (!a) return NULL;
    for (int i = 0; i < *n; i++)
        if (fscanf(f, "%lf%lf", &a[i].x, &a[i].y) != 2 ||
            !isfinite(a[i].x) || !isfinite(a[i].y)) {
            free(a); return NULL;
        }
    return a;
}

double doDai(Diem a, Diem b) {
    return hypot(a.x-b.x, a.y-b.y);
}

double gapKhuc(Diem *a, int n) {
    double s = 0;
    for (int i = n-1; i > 0; i--) s += doDai(a[i], a[i-1]);
    return s;
}

int ghiGanNhat(Diem *a, int n, Diem p) {
    double min = doDai(a[0], p);
    for (int i = 1; i < n; i++)
        if (doDai(a[i], p) < min) min = doDai(a[i], p);
    FILE *f = fopen("DiemGan.txt", "w");
    if (!f) return 0;
    for (int i = 0; i < n; i++) {
        double d = doDai(a[i], p);
        if (d == min || fabs(d-min) <= 8*DBL_EPSILON*min)
            fprintf(f, "%.17g %.17g\n", a[i].x, a[i].y);
    }
    int ok = !ferror(f);
    if (fclose(f) != 0) ok = 0;
    return ok;
}

int main(void) {
    int n; Diem p;
    FILE *f = fopen("Diem.txt", "r");
    if (!f) return 1;
    Diem *a = docDiem(f, &n);
    fclose(f);
    if (!a || n == 0) { free(a); return 1; }
    for (int i = 0; i < n; i++) printf("A%d = (%g, %g)\n", i+1, a[i].x, a[i].y);
    printf("Do dai duong gap khuc: %g\n", gapKhuc(a, n));
    printf("Nhap xA va yA: ");
    if (scanf("%lf%lf", &p.x, &p.y) != 2 || !isfinite(p.x) || !isfinite(p.y)) {
        free(a); return 1;
    }
    int ok = ghiGanNhat(a, n, p);
    if (ok) puts("Da ghi cac diem gan nhat vao DiemGan.txt.");
    free(a);
    return ok ? 0 : 1;
}

