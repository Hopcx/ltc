/* Bai 2-2: Dau sach (input.txt -> output.txt), theo NXB va gia */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ten[100]; char nxb[100]; double gia; } Sach;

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
        docDong(f, a[i].nxb, sizeof a[i].nxb);
        docDong(f, b, sizeof b); a[i].gia = atof(b);
    }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    Sach *a = docDS("input.txt", &n);
    if (!a) { printf("Khong mo duoc input.txt\n"); return 1; }

    char nxb[100];
    printf("Nhap nha xuat ban: ");
    fgets(nxb, sizeof nxb, stdin);
    nxb[strcspn(nxb, "\r\n")] = 0;
    int d = 0;
    for (int i = 0; i < n; i++) if (strcmp(a[i].nxb, nxb) == 0) d++;
    printf("So cuon sach cua NXB \"%s\": %d\n", nxb, d);

    Sach *s = (Sach *)malloc(n * sizeof(Sach));
    memcpy(s, a, n * sizeof(Sach));
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (s[j].gia > s[i].gia) { Sach t = s[i]; s[i] = s[j]; s[j] = t; }
    printf("Sach theo thu tu gia giam dan:\n");
    for (int i = 0; i < n; i++)
        printf("%s | %s | %g\n", s[i].ten, s[i].nxb, s[i].gia);

    FILE *out = fopen("output.txt", "w");
    fprintf(out, "DANH SACH %d DAU SACH\n", n);
    for (int i = 0; i < n; i++)
        fprintf(out, "%d. Ten sach: %s | NXB: %s | Gia: %g\n", i + 1, a[i].ten, a[i].nxb, a[i].gia);
    fclose(out);
    printf("Da luu ket qua vao output.txt\n");
    free(s); free(a);
    return 0;
}
