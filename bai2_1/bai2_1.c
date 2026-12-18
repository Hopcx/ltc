/* Bai 2-1: Hoi khoe sinh vien (input.txt -> ketqua.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ht[100]; double sd; char dv[10]; } TS;

void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (!fgets(s, sz, f)) return;
    s[strcspn(s, "\r\n")] = 0;
}

TS *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[200];
    docDong(f, b, sizeof b); *n = atoi(b);
    TS *a = (TS *)malloc(*n * sizeof(TS));
    for (int i = 0; i < *n; i++) {
        docDong(f, a[i].ht, sizeof a[i].ht);
        docDong(f, b, sizeof b); a[i].sd = atof(b);
        docDong(f, a[i].dv, sizeof a[i].dv);
    }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    TS *a = docDS("input.txt", &n);
    if (!a) { printf("Khong mo duoc input.txt\n"); return 1; }
    FILE *out = fopen("ketqua.txt", "w");

    printf("Danh sach %d thi sinh:\n", n);
    fprintf(out, "DANH SACH %d THI SINH\n", n);
    for (int i = 0; i < n; i++) {
        printf("  %d. %s | %g diem | Don vi %s\n", i + 1, a[i].ht, a[i].sd, a[i].dv);
        fprintf(out, "%d. Ho ten: %s | So diem: %g | Don vi: %s\n", i + 1, a[i].ht, a[i].sd, a[i].dv);
    }

    const char *dv[3] = {"A", "B", "C"};
    double tong[3] = {0, 0, 0};
    for (int i = 0; i < n; i++)
        for (int k = 0; k < 3; k++) if (strcmp(a[i].dv, dv[k]) == 0) tong[k] += a[i].sd;
    int best = 0;
    fprintf(out, "\nTONG DIEM CAC DON VI\n");
    printf("Tong diem cac don vi:\n");
    for (int k = 0; k < 3; k++) {
        printf("  Don vi %s: %g\n", dv[k], tong[k]);
        fprintf(out, "Don vi %s: %g\n", dv[k], tong[k]);
        if (tong[k] > tong[best]) best = k;
    }
    printf("Don vi co tong diem lon nhat: %s (%g)\n", dv[best], tong[best]);
    fprintf(out, "Don vi co tong diem lon nhat: %s (%g)\n", dv[best], tong[best]);

    int *idx = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[idx[j]].sd > a[idx[i]].sd) { int t = idx[i]; idx[i] = idx[j]; idx[j] = t; }
    int top = n < 3 ? n : 3;
    printf("%d thi sinh co diem cao nhat:\n", top);
    fprintf(out, "\n%d THI SINH CO DIEM CAO NHAT\n", top);
    for (int i = 0; i < top; i++) {
        TS *t = &a[idx[i]];
        printf("  %d. %s | %g diem | Don vi %s\n", i + 1, t->ht, t->sd, t->dv);
        fprintf(out, "%d. %s | %g diem | Don vi %s\n", i + 1, t->ht, t->sd, t->dv);
    }
    fclose(out); free(idx); free(a);
    printf("Da luu ket qua vao ketqua.txt\n");
    return 0;
}
