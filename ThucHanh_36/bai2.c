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

typedef struct { char TenChuHo[30]; int SoThanhVien, SoPhong; } Ho;

/* Tra 1: doc du ban ghi, 0: het tep, -1: ban ghi loi. */
int docMot(FILE *f, Ho *t) {
    char b[256], ten[256], du;
    if (!fgets(ten, sizeof ten, f)) return feof(f) ? 0 : -1;
    ten[strcspn(ten, "\r\n")] = 0;
    if (!ten[0] || strlen(ten) >= sizeof t->TenChuHo || !docDong(f, b, sizeof b) ||
        sscanf(b, "%d %c", &t->SoThanhVien, &du) != 1 || t->SoThanhVien < 0 ||
        !docDong(f, b, sizeof b) ||
        sscanf(b, "%d %c", &t->SoPhong, &du) != 1 || t->SoPhong < 0) return -1;
    strcpy(t->TenChuHo, ten);
    return 1;
}

/* Khong co n o dau tep: dem ban ghi, rewind, doc lai. */
Ho *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    Ho t; int r;
    *n = 0;
    while ((r = docMot(f, &t)) == 1) (*n)++;
    if (r < 0 || ferror(f)) { fclose(f); return NULL; }
    rewind(f);
    Ho *a = malloc((*n ? *n : 1) * sizeof(Ho));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++)
        if (docMot(f, &a[i]) != 1) { fclose(f); free(a); return NULL; }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    Ho *a = docDS("ChungCu.txt", &n);
    if (!a) return 1;
    FILE *out = fopen("DongNguoi.txt", "w");
    if (!out) { free(a); return 1; }
    double nguoi = 0, phong = 0; int d = 0;
    puts("Cac ho co so thanh vien le:");
    for (int i = 0; i < n; i++) {
        if (a[i].SoThanhVien % 2 != 0) {
            printf("%s | So thanh vien: %d | So phong: %d\n",
                   a[i].TenChuHo,a[i].SoThanhVien,a[i].SoPhong);
            d++;
        }
        nguoi += a[i].SoThanhVien; phong += a[i].SoPhong;
        if (a[i].SoThanhVien >= 4)
            fprintf(out, "%s\n%d\n%d\n", a[i].TenChuHo,a[i].SoThanhVien,a[i].SoPhong);
    }
    if (!d) puts("Khong co ho nao co so thanh vien le.");
    if (phong) printf("Ty le tong so nguoi / tong so phong: %.4f nguoi/phong\n", nguoi/phong);
    else puts("Tong so phong bang 0, khong tinh duoc ty le.");
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    if (ok) puts("Da ghi cac ho co it nhat 4 nguoi vao DongNguoi.txt.");
    free(a);
    return ok ? 0 : 1;
}

