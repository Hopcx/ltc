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

typedef struct { char ht[256], lop[64], hk[128]; double diem; } HS;

HS *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[256], du;
    if (!docDong(f, b, sizeof b) || sscanf(b, "%d %c", n, &du) != 1 || *n < 0) {
        fclose(f); return NULL;
    }
    HS *a = malloc((*n ? *n : 1) * sizeof(HS));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++) {
        if (!docDong(f, a[i].ht, sizeof a[i].ht) ||
            !docDong(f, a[i].lop, sizeof a[i].lop) ||
            !docDong(f, b, sizeof b) ||
            sscanf(b, "%lf %c", &a[i].diem, &du) != 1 || !isfinite(a[i].diem) ||
            !docDong(f, a[i].hk, sizeof a[i].hk)) {
            fclose(f); free(a); return NULL;
        }
    }
    fclose(f);
    return a;
}

int main(void) {
    int n; char lop[64];
    HS *a = docDS("input.txt", &n);
    if (!a) return 1;
    for (int i = 1; i < n; i++)
        for (int j = n-1; j >= i; j--)
            if (strcmp(a[j-1].lop,a[j].lop) > 0) { HS t = a[j-1]; a[j-1] = a[j]; a[j] = t; }
    printf("Nhap ten lop can tim: ");
    if (!docDong(stdin, lop, sizeof lop)) { free(a); return 1; }
    int k = -1;
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].lop,lop) == 0 && (k < 0 || a[i].diem < a[k].diem)) k = i;
    if (k < 0) printf("Khong co hoc sinh thuoc lop %s.\n", lop);
    else {
        printf("Hoc sinh lop %s co diem thap nhat (%g diem):\n", lop, a[k].diem);
        for (int i = 0; i < n; i++)
            if (strcmp(a[i].lop,lop) == 0 && a[i].diem == a[k].diem)
                printf("%s | Lop: %s | Diem: %g | Hanh kiem: %s\n", a[i].ht,a[i].lop,a[i].diem,a[i].hk);
    }
    FILE *out = fopen("output.txt", "w");
    if (!out) { free(a); return 1; }
    fprintf(out, "%d\n", n);
    for (int i = 0; i < n; i++)
        fprintf(out, "%s\n%s\n%.17g\n%s\n", a[i].ht,a[i].lop,a[i].diem,a[i].hk);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    if (ok) puts("Da ghi danh sach sap xep theo lop vao output.txt.");
    free(a);
    return ok ? 0 : 1;
}

