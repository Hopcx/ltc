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

typedef struct { char TenCau[30]; float TaiTrong; int NamXayDung; } Cau;

/* Tra 1: doc du ban ghi, 0: het tep, -1: ban ghi loi. */
int docMot(FILE *f, Cau *t) {
    char b[256], ten[256], du;
    if (!fgets(ten, sizeof ten, f)) return feof(f) ? 0 : -1;
    ten[strcspn(ten, "\r\n")] = 0;
    if (!ten[0] || strlen(ten) >= sizeof t->TenCau || !docDong(f, b, sizeof b) ||
        sscanf(b, "%f %c", &t->TaiTrong, &du) != 1 || !isfinite(t->TaiTrong) ||
        !docDong(f, b, sizeof b) ||
        sscanf(b, "%d %c", &t->NamXayDung, &du) != 1) return -1;
    strcpy(t->TenCau, ten);
    return 1;
}

/* Khong co n o dau tep: dem ban ghi, rewind, doc lai. */
Cau *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    Cau t; int r;
    *n = 0;
    while ((r = docMot(f, &t)) == 1) (*n)++;
    if (r < 0 || ferror(f)) { fclose(f); return NULL; }
    rewind(f);
    Cau *a = malloc((*n ? *n : 1) * sizeof(Cau));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++)
        if (docMot(f, &a[i]) != 1) { fclose(f); free(a); return NULL; }
    fclose(f);
    return a;
}

void inCau(Cau c) {
    printf("%s | Tai trong: %g | Nam xay dung: %d\n", c.TenCau,c.TaiTrong,c.NamXayDung);
}

int main(void) {
    int n, nam;
    Cau *a = docDS("cau1.txt", &n);
    if (!a) return 1;
    printf("Danh sach %d cau:\n", n);
    for (int i = 0; i < n; i++) inCau(a[i]);
    int *idx = malloc((n ? n : 1) * sizeof(int));
    if (!idx) { free(a); return 1; }
    for (int i = 0; i < n; i++) idx[i] = i;
    int top = n < 5 ? n : 5;
    for (int i = 0; i < top; i++)
        for (int j = i+1; j < n; j++)
            if (a[idx[j]].TaiTrong < a[idx[i]].TaiTrong ||
                (a[idx[j]].TaiTrong == a[idx[i]].TaiTrong && idx[j] < idx[i])) {
                int t = idx[i]; idx[i] = idx[j]; idx[j] = t;
            }
    FILE *out = fopen("cau2.txt", "w");
    if (!out) { free(idx); free(a); return 1; }
    for (int i = 0; i < top; i++) {
        Cau c = a[idx[i]];
        fprintf(out, "%s\n%.9g\n%d\n", c.TenCau,c.TaiTrong,c.NamXayDung);
    }
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    free(idx);
    if (!ok) { free(a); return 1; }
    printf("Da ghi %d cau co tai trong nho nhat vao cau2.txt.\n", top);
    printf("Nhap nam t: ");
    if (scanf("%d", &nam) != 1) { free(a); return 1; }
    int d = 0;
    printf("Cac cau xay dung truoc nam %d:\n", nam);
    for (int i = 0; i < n; i++)
        if (a[i].NamXayDung < nam) { inCau(a[i]); d++; }
    printf("Tong so cau: %d\n", d);
    free(a);
    return 0;
}

