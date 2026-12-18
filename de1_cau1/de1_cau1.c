/* De 1 - Cau 1: Day n diem; doan thang ngoai duong tron (O, R) thuoc goc phan tu II; tam giac deu dien tich lon nhat */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EPS 1e-6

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

double doDai(Diem a, Diem b) { return hypot(a.x - b.x, a.y - b.y); }

int thuocGocII(Diem a) { return a.x < 0 && a.y > 0; }

/* Khoang cach tu goc toa do O den doan thang ab */
double kcOdenDoan(Diem a, Diem b) {
    double dx = b.x - a.x, dy = b.y - a.y, l2 = dx * dx + dy * dy, t = 0;
    if (l2 > 0) t = -(a.x * dx + a.y * dy) / l2;
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    return hypot(a.x + t * dx, a.y + t * dy);
}

/* Doan ab nam hoan toan ngoai hinh tron (O,R) va thuoc goc phan tu II */
int doanHopLe(Diem a, Diem b, double R) {
    return thuocGocII(a) && thuocGocII(b) && kcOdenDoan(a, b) > R;
}

int demDoan(Diem *p, int n, double R) {
    int d = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (doanHopLe(p[i], p[j], R)) {
                d++;
                printf("  doan: diem %d (%g, %g) - diem %d (%g, %g)\n",
                       i + 1, p[i].x, p[i].y, j + 1, p[j].x, p[j].y);
            }
    return d;
}

int tamGiacDeu(Diem a, Diem b, Diem c) {
    double ab = doDai(a, b), bc = doDai(b, c), ca = doDai(c, a);
    return ab > EPS && fabs(ab - bc) < EPS && fabs(bc - ca) < EPS;
}

double dienTich(Diem a, Diem b, Diem c) {
    return 0.5 * fabs((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y));
}

int main(void) {
    char ten[256]; int n; double R;
    printf("Nhap ten tep: ");
    scanf("%255s", ten);
    FILE *f = fopen(ten, "r");
    if (!f) { printf("Khong mo duoc tep %s\n", ten); return 1; }
    Diem *p = docDiem(f, &n);
    fclose(f);
    printf("\n");
    inDiem(p, n);

    printf("Nhap ban kinh R: ");
    scanf("%lf", &R);
    printf("Cac doan thang ngoai duong tron tam O, ban kinh %g va thuoc goc phan tu II:\n", R);
    int d = demDoan(p, n, R);
    printf("=> So doan thang: %d\n", d);

    int bi = -1, bj = -1, bk = -1; double mx = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            for (int k = j + 1; k < n; k++)
                if (tamGiacDeu(p[i], p[j], p[k])) {
                    double s = dienTich(p[i], p[j], p[k]);
                    if (bi < 0 || s > mx) { mx = s; bi = i; bj = j; bk = k; }
                }
    if (bi < 0) printf("Khong co tam giac deu nao\n");
    else printf("Tam giac deu dien tich lon nhat: diem %d (%g, %g), diem %d (%g, %g), diem %d (%g, %g); S = %.4f\n",
                bi + 1, p[bi].x, p[bi].y, bj + 1, p[bj].x, p[bj].y, bk + 1, p[bk].x, p[bk].y, mx);
    free(p);
    return 0;
}
