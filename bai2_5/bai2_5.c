/* Bai 2-5: O to van tai (oto.txt -> Output.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int bks; double tt; char cty; } Oto;

void docDong(FILE *f, char *s, int sz) {
    s[0] = 0;
    if (!fgets(s, sz, f)) return;
    s[strcspn(s, "\r\n")] = 0;
}

Oto *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[100];
    docDong(f, b, sizeof b); *n = atoi(b);
    Oto *a = (Oto *)malloc(*n * sizeof(Oto));
    for (int i = 0; i < *n; i++) {
        docDong(f, b, sizeof b); a[i].bks = atoi(b);
        docDong(f, b, sizeof b); a[i].tt = atof(b);
        docDong(f, b, sizeof b); a[i].cty = b[0];
    }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    Oto *a = docDS("oto.txt", &n);
    if (!a) { printf("Khong mo duoc oto.txt\n"); return 1; }
    FILE *out = fopen("Output.txt", "w");

    printf("Danh sach %d o to:\n", n);
    fprintf(out, "DANH SACH %d O TO VAN TAI\n", n);
    for (int i = 0; i < n; i++) {
        printf("  %d. BKS: %d | Trong tai: %g | Cong ty: %c\n", i + 1, a[i].bks, a[i].tt, a[i].cty);
        fprintf(out, "%d. BKS: %d | Trong tai: %g | Cong ty: %c\n", i + 1, a[i].bks, a[i].tt, a[i].cty);
    }

    int d = 0;
    for (int i = 0; i < n; i++) if (a[i].cty == 'B' && a[i].bks % 3 == 0) d++;
    printf("So o to cong ty B co BKS chia het cho 3: %d\n", d);
    fprintf(out, "\nSo o to cong ty B co BKS chia het cho 3: %d\n", d);

    int *idx = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) idx[i] = i;
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[idx[j]].tt < a[idx[i]].tt) { int t = idx[i]; idx[i] = idx[j]; idx[j] = t; }
    int top = n < 3 ? n : 3;
    printf("%d o to co trong tai nho nhat:\n", top);
    fprintf(out, "\n%d O TO CO TRONG TAI NHO NHAT\n", top);
    for (int i = 0; i < top; i++) {
        Oto *t = &a[idx[i]];
        printf("  %d. BKS: %d | Trong tai: %g | Cong ty: %c\n", i + 1, t->bks, t->tt, t->cty);
        fprintf(out, "%d. BKS: %d | Trong tai: %g | Cong ty: %c\n", i + 1, t->bks, t->tt, t->cty);
    }
    fclose(out); free(idx); free(a);
    printf("Da luu ket qua vao Output.txt\n");
    return 0;
}
