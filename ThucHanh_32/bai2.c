#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int docDong(FILE *f, char *s, int sz) {
    if (!fgets(s, sz, f)) return 0;
    if (!strchr(s, '\n') && !feof(f)) return 0;
    s[strcspn(s, "\r\n")] = 0;
    return s[0] != 0;
}

typedef struct { char ma[64], ht[256]; double luong; char phong; } NV;

NV *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[256], du;
    if (!docDong(f, b, sizeof b) || sscanf(b, "%d %c", n, &du) != 1 || *n < 0) {
        fclose(f); return NULL;
    }
    NV *a = malloc((*n ? *n : 1) * sizeof(NV));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++) {
        if (!docDong(f, a[i].ma, sizeof a[i].ma) ||
            !docDong(f, a[i].ht, sizeof a[i].ht) ||
            !docDong(f, b, sizeof b) ||
            sscanf(b, "%lf %c %c", &a[i].luong, &a[i].phong, &du) != 2 ||
            !isfinite(a[i].luong) || a[i].luong < 0 ||
            a[i].phong < 'A' || a[i].phong > 'C') {
            fclose(f); free(a); return NULL;
        }
    }
    fclose(f);
    return a;
}

void inKetQua(FILE *f, NV *a, int n) {
    long double tong[3] = {0}, tb[3] = {0}; int dem[3] = {0};
    for (int i = 0; i < n; i++) {
        int k = a[i].phong-'A';
        tong[k] += a[i].luong; dem[k]++;
    }
    int best = -1;
    fprintf(f, "Luong trung binh theo phong:\n");
    for (int k = 0; k < 3; k++) {
        if (!dem[k]) { fprintf(f, "Phong %c: khong co nhan vien.\n", 'A'+k); continue; }
        tb[k] = tong[k]/dem[k];
        fprintf(f, "Phong %c: %.2Lf (%d nhan vien)\n", 'A'+k, tb[k], dem[k]);
        if (best < 0 || tb[k] > tb[best]) best = k;
    }
    if (best >= 0) {
        fprintf(f, "Phong co luong trung binh cao nhat:");
        for (int k = 0; k < 3; k++)
            if (dem[k] && tb[k] == tb[best]) fprintf(f, " %c", 'A'+k);
        fprintf(f, " (%.2Lf)\n", tb[best]);
    }
    fprintf(f, "\nDanh sach %d nhan vien theo luong tang dan:\n", n);
    for (int i = 0; i < n; i++)
        fprintf(f, "%d. %s | %s | Luong: %.2f | Phong: %c\n",
                i+1, a[i].ma, a[i].ht, a[i].luong, a[i].phong);
}

int main(void) {
    int n;
    NV *a = docDS("input.txt", &n);
    if (!a) return 1;
    for (int i = 1; i < n; i++)
        for (int j = n-1; j >= i; j--)
            if (a[j-1].luong > a[j].luong) { NV t = a[j-1]; a[j-1] = a[j]; a[j] = t; }
    FILE *out = fopen("output.txt", "w");
    if (!out) { free(a); return 1; }
    inKetQua(stdout, a, n);
    inKetQua(out, a, n);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    free(a);
    return ok ? 0 : 1;
}

