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

typedef struct { char HoTen[50]; float ChieuCao, CanNang; } VDV;

/* Tra 1: doc du ban ghi, 0: het tep, -1: ban ghi loi. */
int docMot(FILE *f, VDV *t) {
    char b[256], ten[256], du;
    if (!fgets(ten, sizeof ten, f)) return feof(f) ? 0 : -1;
    ten[strcspn(ten, "\r\n")] = 0;
    if (!ten[0] || strlen(ten) >= sizeof t->HoTen || !docDong(f, b, sizeof b) ||
        sscanf(b, "%f %c", &t->ChieuCao, &du) != 1 || !isfinite(t->ChieuCao) ||
        !docDong(f, b, sizeof b) ||
        sscanf(b, "%f %c", &t->CanNang, &du) != 1 || !isfinite(t->CanNang)) return -1;
    strcpy(t->HoTen, ten);
    return 1;
}

/* Khong co n o dau tep: dem ban ghi, rewind, doc lai. */
VDV *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    VDV t; int r;
    *n = 0;
    while ((r = docMot(f, &t)) == 1) (*n)++;
    if (r < 0 || ferror(f)) { fclose(f); return NULL; }
    rewind(f);
    VDV *a = malloc((*n ? *n : 1) * sizeof(VDV));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++)
        if (docMot(f, &a[i]) != 1) { fclose(f); free(a); return NULL; }
    fclose(f);
    return a;
}

void inVDV(FILE *f, VDV v) {
    fprintf(f, "%s | Chieu cao: %g | Can nang: %g kg\n", v.HoTen,v.ChieuCao,v.CanNang);
}

int main(void) {
    int n;
    VDV *a = docDS("Bongchuyen.txt", &n);
    if (!a) return 1;
    FILE *out = fopen("Bongchuyen.out", "w");
    if (!out) { free(a); return 1; }
    double s = 0;
    printf("Danh sach %d cau thu:\n", n);
    for (int i = 0; i < n; i++) {
        inVDV(stdout, a[i]);
        if (a[i].CanNang > 60) inVDV(out, a[i]);
        s += a[i].ChieuCao;
    }
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    if (ok) puts("Da ghi cac cau thu tren 60 kg vao Bongchuyen.out.");
    if (n) printf("Chieu cao trung binh: %.4f\n", s/n);
    else puts("Danh sach rong, khong tinh duoc chieu cao trung binh.");
    free(a);
    return ok ? 0 : 1;
}

