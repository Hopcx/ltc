/* Bai 2-3: Dau sach (TenSach, NamXB, Gia) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ten[100]; int nam; double gia; } Sach;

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
        docDong(f, a[i].ten, sizeof a[i].ten);
        docDong(f, b, sizeof b); a[i].nam = atoi(b);
        docDong(f, b, sizeof b); a[i].gia = atof(b);
    }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    Sach *a = docDS("input.txt", &n);
    if (!a) { printf("Khong mo duoc input.txt\n"); return 1; }

    char ten[100];
    printf("Nhap ten sach can tim: ");
    fgets(ten, sizeof ten, stdin);
    ten[strcspn(ten, "\r\n")] = 0;
    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcmp(a[i].ten, ten) == 0) {
            printf("Tim thay: %s | Nam XB: %d | Gia: %g\n", a[i].ten, a[i].nam, a[i].gia);
            found = 1;
        }
    if (!found) printf("Khong tim thay sach \"%s\"\n", ten);

    double s = 0; int d = 0;
    for (int i = 0; i < n; i++)
        if (a[i].nam >= 2011 && a[i].nam <= 2013) { s += a[i].gia; d++; }
    if (d) printf("Gia trung binh sach xuat ban 2011-2013 (%d cuon): %.2f\n", d, s / d);
    else printf("Khong co sach xuat ban trong khoang 2011-2013\n");

    FILE *out = fopen("output.txt", "w");
    fprintf(out, "DANH SACH %d DAU SACH\n", n);
    for (int i = 0; i < n; i++)
        fprintf(out, "%d. Ten sach: %s | Nam XB: %d | Gia: %g\n", i + 1, a[i].ten, a[i].nam, a[i].gia);
    if (d) fprintf(out, "\nGia trung binh sach xuat ban 2011-2013: %.2f\n", s / d);
    fclose(out);
    printf("Da luu ket qua vao output.txt\n");
    free(a);
    return 0;
}
