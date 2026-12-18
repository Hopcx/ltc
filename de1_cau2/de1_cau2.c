/* De 1 - Cau 2: O to van tai (input.txt): BKS (xau), TT (thuc), CT (ky tu '1'..'4') */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char bks[30]; double tt; char ct; } Oto;

void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (!fgets(s, sz, f)) return;
    s[strcspn(s, "\r\n")] = 0;
}

Oto *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[100];
    docDong(f, b, sizeof b); *n = atoi(b);
    Oto *a = (Oto *)malloc(*n * sizeof(Oto));
    for (int i = 0; i < *n; i++) {
        docDong(f, a[i].bks, sizeof a[i].bks);
        docDong(f, b, sizeof b); a[i].tt = atof(b);
        docDong(f, b, sizeof b); a[i].ct = b[0];
    }
    fclose(f);
    return a;
}

void inOto(FILE *f, int stt, Oto *o) {
    fprintf(f, "%d. BKS: %s | Trong tai: %g | Cong ty: %c\n", stt, o->bks, o->tt, o->ct);
}

/* Cau 1: cac xe co trong tai lon nhat cua cong ty c */
void xeLonNhatCuaCongTy(Oto *a, int n, char c) {
    double mx = -1; int co = 0;
    for (int i = 0; i < n; i++)
        if (a[i].ct == c && (!co || a[i].tt > mx)) { mx = a[i].tt; co = 1; }
    if (!co) { printf("Cong ty %c khong co o to nao\n", c); return; }
    printf("Cac xe co trong tai lon nhat (%g) cua cong ty %c:\n", mx, c);
    for (int i = 0; i < n; i++)
        if (a[i].ct == c && a[i].tt == mx) inOto(stdout, i + 1, &a[i]);
}

/* Cau 2: trong tai trung binh tung cong ty, cong ty nho nhat */
void trungBinhCongTy(Oto *a, int n) {
    double tong[5] = {0}; int dem[5] = {0};
    for (int i = 0; i < n; i++)
        if (a[i].ct >= '1' && a[i].ct <= '4') { tong[a[i].ct - '0'] += a[i].tt; dem[a[i].ct - '0']++; }
    int best = 0; double tbBest = 0;
    for (int c = 1; c <= 4; c++) {
        if (dem[c] == 0) { printf("  Cong ty %d: khong co o to\n", c); continue; }
        double tb = tong[c] / dem[c];
        printf("  Cong ty %d: %d xe, trong tai trung binh = %.3f\n", c, dem[c], tb);
        if (!best || tb < tbBest) { best = c; tbBest = tb; }
    }
    if (best) printf("Cong ty co trong tai trung binh nho nhat: %d (%.3f)\n", best, tbBest);
}

/* Cau 3: k o to co trong tai lon nhat -> out.txt */
void xuatKXeLonNhat(Oto *a, int n, int k, const char *ten) {
    int *idx = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[idx[j]].tt > a[idx[i]].tt) { int t = idx[i]; idx[i] = idx[j]; idx[j] = t; }
    FILE *f = fopen(ten, "w");
    fprintf(f, "%d O TO CO TRONG TAI LON NHAT\n", k);
    for (int i = 0; i < k; i++) inOto(f, i + 1, &a[idx[i]]);
    fclose(f); free(idx);
}

int main(void) {
    int n;
    Oto *a = docDS("input.txt", &n);
    if (!a) { printf("Khong mo duoc input.txt\n"); return 1; }
    printf("Danh sach %d o to:\n", n);
    for (int i = 0; i < n; i++) inOto(stdout, i + 1, &a[i]);

    char c;
    printf("\nNhap cong ty (1-4): ");
    scanf(" %c", &c);
    xeLonNhatCuaCongTy(a, n, c);

    printf("\nTrong tai trung binh cac cong ty:\n");
    trungBinhCongTy(a, n);

    int k;
    do {
        printf("\nNhap k (1 <= k <= %d): ", n);
        if (scanf("%d", &k) != 1) return 1;
    } while (k < 1 || k > n);
    xuatKXeLonNhat(a, n, k, "out.txt");
    printf("Da luu %d o to co trong tai lon nhat vao out.txt\n", k);
    free(a);
    return 0;
}
