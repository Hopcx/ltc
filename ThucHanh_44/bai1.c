#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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

int gocII(Diem a) { return a.x < 0 && a.y > 0; }

int trungBinhDoan(Diem *a, int n, double *tb) {
    double s = 0; long long d = 0;
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++)
            if (gocII(a[i]) && gocII(a[j])) { s += doDai(a[i], a[j]); d++; }
    if (!d) return 0;
    *tb = s/d;
    return 1;
}

int main(void) {
    char ten[256]; int n;
    printf("Nhap ten tep toa do: ");
    if (!fgets(ten, sizeof ten, stdin)) return 1;
    ten[strcspn(ten, "\r\n")] = 0;
    FILE *f = fopen(ten, "r");
    if (!f) return 1;
    Diem *a = docDiem(f, &n);
    fclose(f);
    if (!a) return 1;
    if (n > 0) {
        Diem O = {0, 0};
        int k = 0;
        for (int i = 1; i < n; i++)
            if (doDai(a[i], O) > doDai(a[k], O)) k = i;
        printf("Diem xa goc O(0, 0) nhat: A%d (%g, %g), khoang cach = %g\n",
               k+1, a[k].x, a[k].y, doDai(a[k], O));
    } else puts("Day diem rong.");
    double tb;
    if (trungBinhDoan(a, n, &tb))
        printf("Do dai trung binh cac doan trong goc phan tu II: %g\n", tb);
    else puts("Khong co doan nao trong goc phan tu II.");
    free(a);
    return 0;
}

