/* Bai 2-6: Cua hang sach (sach.txt -> output.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ms[30]; char ts[100]; char ttg[100]; int nxb; double gia; } Sach;

void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (!fgets(s, sz, f)) return;
    s[strcspn(s, "\r\n")] = 0;
}

Sach *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[200];
    docDong(f, b, sizeof b); *n = atoi(b);
    Sach *a = (Sach *)malloc(*n * sizeof(Sach));
    for (int i = 0; i < *n; i++) {
        docDong(f, a[i].ms, sizeof a[i].ms);
        docDong(f, a[i].ts, sizeof a[i].ts);
        docDong(f, a[i].ttg, sizeof a[i].ttg);
        docDong(f, b, sizeof b); a[i].nxb = atoi(b);
        docDong(f, b, sizeof b); a[i].gia = atof(b);
    }
    fclose(f);
    return a;
}

void inSach(FILE *f, int stt, Sach *s) {
    fprintf(f, "%d. MS: %s | TS: %s | Tac gia: %s | NXB: %d | Gia: %g\n",
            stt, s->ms, s->ts, s->ttg, s->nxb, s->gia);
}

int main(void) {
    int n;
    Sach *a = docDS("sach.txt", &n);
    if (!a) { printf("Khong mo duoc sach.txt\n"); return 1; }

    char ten[100]; double gia;
    printf("Nhap ten sach: ");
    fgets(ten, sizeof ten, stdin);
    ten[strcspn(ten, "\r\n")] = 0;
    printf("Nhap gia: ");
    scanf("%lf", &gia);
    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].ts, ten) == 0 && a[i].gia == gia) {
            printf("Tim thay: "); inSach(stdout, i + 1, &a[i]); found = 1;
        }
    if (!found) printf("Khong tim thay sach \"%s\" gia %g\n", ten, gia);

    Sach *s = (Sach *)malloc(n * sizeof(Sach));
    memcpy(s, a, n * sizeof(Sach));
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (s[j].gia < s[i].gia) { Sach t = s[i]; s[i] = s[j]; s[j] = t; }
    printf("Sach theo gia tang dan:\n");
    for (int i = 0; i < n; i++) inSach(stdout, i + 1, &s[i]);

    FILE *out = fopen("output.txt", "w");
    fprintf(out, "DANH SACH %d SACH\n", n);
    for (int i = 0; i < n; i++) inSach(out, i + 1, &a[i]);
    fclose(out);
    printf("Da luu ket qua vao output.txt\n");
    free(s); free(a);
    return 0;
}
