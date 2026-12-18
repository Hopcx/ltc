/* Bai 2-4: Code sinh vien UTC (code.inp -> output.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ht[100]; double sd; char lop[10]; } TS;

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
        docDong(f, a[i].lop, sizeof a[i].lop);
    }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    TS *a = docDS("code.inp", &n);
    if (!a) { printf("Khong mo duoc code.inp\n"); return 1; }
    FILE *out = fopen("output.txt", "w");

    printf("Danh sach %d thi sinh:\n", n);
    fprintf(out, "DANH SACH %d THI SINH\n", n);
    for (int i = 0; i < n; i++) {
        printf("  %d. %s | %g diem | Lop %s\n", i + 1, a[i].ht, a[i].sd, a[i].lop);
        fprintf(out, "%d. Ho ten: %s | Diem: %g | Lop: %s\n", i + 1, a[i].ht, a[i].sd, a[i].lop);
    }

    const char *lop[3] = {"A1", "A2", "A3"};
    double tong[3] = {0}; int dem[3] = {0};
    for (int i = 0; i < n; i++)
        for (int k = 0; k < 3; k++)
            if (strcmp(a[i].lop, lop[k]) == 0) { tong[k] += a[i].sd; dem[k]++; }
    int best = 0;
    printf("Thong ke theo lop:\n");
    fprintf(out, "\nTHONG KE THEO LOP\n");
    for (int k = 0; k < 3; k++) {
        double tb = dem[k] ? tong[k] / dem[k] : 0;
        printf("  Lop %s: %d thi sinh, tong = %g, trung binh = %.2f\n", lop[k], dem[k], tong[k], tb);
        fprintf(out, "Lop %s: %d thi sinh, tong = %g, trung binh = %.2f\n", lop[k], dem[k], tong[k], tb);
        if (tong[k] > tong[best]) best = k;
    }
    printf("Lop co tong diem lon nhat: %s (%g)\n", lop[best], tong[best]);
    fprintf(out, "Lop co tong diem lon nhat: %s (%g)\n", lop[best], tong[best]);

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
        printf("  %d. %s | %g diem | Lop %s\n", i + 1, t->ht, t->sd, t->lop);
        fprintf(out, "%d. %s | %g diem | Lop %s\n", i + 1, t->ht, t->sd, t->lop);
    }
    fclose(out); free(idx); free(a);
    printf("Da luu ket qua vao output.txt\n");
    return 0;
}
