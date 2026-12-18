/* Bai 1-4: n hinh chu nhat (chunhat.txt) */
#include <stdio.h>
#include <stdlib.h>

typedef struct { double dai, rong; } HCN;

HCN *docHCN(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    fscanf(f, "%d", n);
    HCN *h = (HCN *)malloc(*n * sizeof(HCN));
    for (int i = 0; i < *n; i++) fscanf(f, "%lf %lf", &h[i].dai, &h[i].rong);
    fclose(f);
    return h;
}

double dienTich(HCN h) { return h.dai * h.rong; }

int main(void) {
    int n;
    HCN *h = docHCN("chunhat.txt", &n);
    if (!h) { printf("Khong mo duoc tep chunhat.txt\n"); return 1; }
    printf("Co %d hinh chu nhat:\n", n);
    for (int i = 0; i < n; i++)
        printf("  Hinh %d: dai = %g, rong = %g, dien tich = %g\n", i + 1, h[i].dai, h[i].rong, dienTich(h[i]));

    double s = 0;
    for (int i = 0; i < n; i++) s += dienTich(h[i]);
    printf("Dien tich trung binh: %.4f\n", n ? s / n : 0.0);

    if (n > 0) {
        int k = 0;
        for (int i = 1; i < n; i++) if (dienTich(h[i]) > dienTich(h[k])) k = i;
        printf("Hinh co dien tich lon nhat: hinh %d (dai = %g, rong = %g, S = %g)\n",
               k + 1, h[k].dai, h[k].rong, dienTich(h[k]));
    }
    free(h);
    return 0;
}
