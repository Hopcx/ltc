/* Bai 1-3: Day n diem */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { double x, y; } Diem;

Diem *docDiem(FILE *f, int *n) {
    fscanf(f, "%d", n);
    Diem *p = (Diem *)malloc(*n * sizeof(Diem));
    for (int i = 0; i < *n; i++) fscanf(f, "%lf %lf", &p[i].x, &p[i].y);
    return p;
}

void inDiem(Diem *p, int n) {
    for (int i = 0; i < n; i++) printf("Diem %d: (%g, %g)\n", i + 1, p[i].x, p[i].y);
}

double khoangCachTrucHoanh(Diem d) { return fabs(d.y); }

double doDai(Diem a, Diem b) { return hypot(a.x - b.x, a.y - b.y); }

int main(void) {
    char ten[256]; int n;
    printf("Nhap ten tep: ");
    scanf("%255s", ten);
    FILE *f = fopen(ten, "r");
    if (!f) { printf("Khong mo duoc tep %s\n", ten); return 1; }
    Diem *p = docDiem(f, &n);
    fclose(f);
    inDiem(p, n);

    printf("Khoang cach tu cac diem den truc hoanh:\n");
    for (int i = 0; i < n; i++)
        printf("  Diem %d: %g\n", i + 1, khoangCachTrucHoanh(p[i]));

    if (n < 2) { printf("Can it nhat 2 diem de tao doan thang\n"); free(p); return 0; }
    int bi = 0, bj = 1; double mx = doDai(p[0], p[1]);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            double d = doDai(p[i], p[j]);
            if (d > mx) { mx = d; bi = i; bj = j; }
        }
    printf("Doan thang dai nhat: diem %d (%g, %g) - diem %d (%g, %g), do dai = %.4f\n",
           bi + 1, p[bi].x, p[bi].y, bj + 1, p[bj].x, p[bj].y, mx);
    free(p);
    return 0;
}
