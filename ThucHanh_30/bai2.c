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

typedef struct { char ht[256]; double sd; char dv[10]; } TS;

TS *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[256], du;
    if (!docDong(f, b, sizeof b) || sscanf(b, "%d %c", n, &du) != 1 || *n < 0) {
        fclose(f); return NULL;
    }
    TS *a = malloc((*n ? *n : 1) * sizeof(TS));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++) {
        if (!docDong(f, a[i].ht, sizeof a[i].ht) ||
            !docDong(f, b, sizeof b) ||
            sscanf(b, "%lf %c", &a[i].sd, &du) != 1 || !isfinite(a[i].sd) ||
            !docDong(f, a[i].dv, sizeof a[i].dv) ||
            (strcmp(a[i].dv,"A1") && strcmp(a[i].dv,"A2") && strcmp(a[i].dv,"A3"))) {
            fclose(f); free(a); return NULL;
        }
    }
    fclose(f);
    return a;
}

void inTS(FILE *f, int stt, TS t) {
    fprintf(f, "%d. %s | Diem: %g | Truong: %s\n", stt, t.ht, t.sd, t.dv);
}

void inKetQua(FILE *f, TS *a, int n, const int *idx) {
    long double tong[3] = {0}; int dem[3] = {0};
    const char *dv[] = {"A1","A2","A3"};
    fprintf(f, "Danh sach %d thi sinh:\n", n);
    for (int i = 0; i < n; i++) {
        inTS(f, i+1, a[i]);
        for (int k = 0; k < 3; k++)
            if (strcmp(a[i].dv, dv[k]) == 0) { tong[k] += a[i].sd; dem[k]++; }
    }
    fprintf(f, "\nThong ke theo truong:\n");
    int best = -1;
    for (int k = 0; k < 3; k++) {
        if (dem[k]) fprintf(f, "%s: %d thi sinh, tong diem = %Lg, diem trung binh = %.2Lf\n",
                            dv[k], dem[k], tong[k], tong[k]/dem[k]);
        else fprintf(f, "%s: tong diem = 0, khong co thi sinh.\n", dv[k]);
        if (dem[k] && (best < 0 || tong[k] > tong[best])) best = k;
    }
    if (!n) { return; }
    fprintf(f, "Truong co tong diem lon nhat:");
    for (int k = 0; k < 3; k++)
        if (dem[k] && tong[k] == tong[best]) fprintf(f, " %s", dv[k]);
    fprintf(f, " (%Lg diem)\n", tong[best]);
    int top = n < 3 ? n : 3;
    fprintf(f, "\n%d thi sinh co diem cao nhat:\n", top);
    for (int i = 0; i < top; i++) inTS(f, i+1, a[idx[i]]);
}

int main(void) {
    int n;
    TS *a = docDS("input.txt", &n);
    if (!a) return 1;
    int *idx = malloc((n ? n : 1) * sizeof(int));
    if (!idx) { free(a); return 1; }
    for (int i = 0; i < n; i++) idx[i] = i;
    int top = n < 3 ? n : 3;
    for (int i = 0; i < top; i++)
        for (int j = i+1; j < n; j++)
            if (a[idx[j]].sd > a[idx[i]].sd ||
                (a[idx[j]].sd == a[idx[i]].sd && idx[j] < idx[i])) {
                int t = idx[i]; idx[i] = idx[j]; idx[j] = t;
            }
    FILE *out = fopen("output.txt", "w");
    if (!out) { free(idx); free(a); return 1; }
    inKetQua(stdout, a, n, idx);
    inKetQua(out, a, n, idx);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    free(idx); free(a);
    return ok ? 0 : 1;
}

