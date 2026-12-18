/* De 2 - Cau 2: Mat hang (hanghoa.txt): ma hang, ten hang, gia, han su dung (dd/mm/yyyy), moi muc 4 dong */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int ngay, thang, nam; } Ngay;
typedef struct { char ma[30]; char ten[100]; double gia; Ngay han; } MatHang;

void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (!fgets(s, sz, f)) return;
    s[strcspn(s, "\r\n")] = 0;
}

MatHang *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[100];
    docDong(f, b, sizeof b); *n = atoi(b); 
    MatHang *a = (MatHang *)malloc(*n * sizeof(MatHang));
    for (int i = 0; i < *n; i++) {
        docDong(f, a[i].ma, sizeof a[i].ma);
        docDong(f, a[i].ten, sizeof a[i].ten);
        docDong(f, b, sizeof b); a[i].gia = atof(b);
        docDong(f, b, sizeof b);
        sscanf(b, "%d/%d/%d", &a[i].han.ngay, &a[i].han.thang, &a[i].han.nam);
    }
    fclose(f);
    return a;
}

void inMatHang(FILE *f, int stt, MatHang *m) {
    fprintf(f, "%d. Ma: %s | Ten: %s | Gia: %g | HSD: %02d/%02d/%04d\n",
            stt, m->ma, m->ten, m->gia, m->han.ngay, m->han.thang, m->han.nam);
}

int cungNgay(Ngay a, Ngay b) { return a.ngay == b.ngay && a.thang == b.thang && a.nam == b.nam; }

int main(void) {
    int n;
    MatHang *a = docDS("hanghoa.txt", &n);
    if (!a) { printf("Khong mo duoc hanghoa.txt\n"); return 1; }
    printf("Danh sach %d mat hang:\n", n);
    for (int i = 0; i < n; i++) inMatHang(stdout, i + 1, &a[i]);

    Ngay t;
    printf("\nNhap thoi gian (dd/mm/yyyy): ");
    scanf("%d/%d/%d", &t.ngay, &t.thang, &t.nam);
    printf("Cac mat hang het han vao %02d/%02d/%04d:\n", t.ngay, t.thang, t.nam);
    int d = 0;
    for (int i = 0; i < n; i++)
        if (cungNgay(a[i].han, t)) { inMatHang(stdout, i + 1, &a[i]); d++; }
    if (!d) printf("  (khong co mat hang nao)\n");

    double g;
    printf("\nNhap gia cho truoc: ");
    scanf("%lf", &g);
    FILE *out = fopen("giaduoi.txt", "w");
    fprintf(out, "CAC MAT HANG CO GIA DUOI %g\n", g);
    int m = 0;
    for (int i = 0; i < n; i++)
        if (a[i].gia < g) { inMatHang(out, ++m, &a[i]); }
    fclose(out);
    printf("Da luu %d mat hang co gia duoi %g vao giaduoi.txt\n", m, g);
    free(a);
    return 0;
}
