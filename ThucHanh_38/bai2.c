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

typedef struct { char HoTen[50]; char Benh; int Tuoi; } BN;

/* Tra 1: doc du ban ghi, 0: het tep, -1: ban ghi loi. */
int docMot(FILE *f, BN *t) {
    char b[256], ten[256], du;
    if (!fgets(ten, sizeof ten, f)) return feof(f) ? 0 : -1;
    ten[strcspn(ten, "\r\n")] = 0;
    if (!ten[0] || strlen(ten) >= sizeof t->HoTen || !docDong(f, b, sizeof b) ||
        sscanf(b, " %c %c", &t->Benh, &du) != 1 || t->Benh < 'A' || t->Benh > 'C' ||
        !docDong(f, b, sizeof b) ||
        sscanf(b, "%d %c", &t->Tuoi, &du) != 1 || t->Tuoi < 0) return -1;
    strcpy(t->HoTen, ten);
    return 1;
}

/* Khong co n o dau tep: dem ban ghi, rewind, doc lai. */
BN *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    BN t; int r;
    *n = 0;
    while ((r = docMot(f, &t)) == 1) (*n)++;
    if (r < 0 || ferror(f)) { fclose(f); return NULL; }
    rewind(f);
    BN *a = malloc((*n ? *n : 1) * sizeof(BN));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++)
        if (docMot(f, &a[i]) != 1) { fclose(f); free(a); return NULL; }
    fclose(f);
    return a;
}

int ghiTheoBenh(const char *ten, BN *a, int n, char benh) {
    FILE *out = fopen(ten, "w");
    if (!out) return 0;
    for (int i = 0; i < n; i++)
        if (a[i].Benh == benh) fprintf(out, "%s\n%c\n%d\n", a[i].HoTen,a[i].Benh,a[i].Tuoi);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    return ok;
}

int main(void) {
    int n;
    BN *a = docDS("BenhNhan.txt", &n);
    if (!a) return 1;
    double s = 0; int d = 0;
    printf("Danh sach %d benh nhan:\n", n);
    for (int i = 0; i < n; i++) {
        printf("%s | Viem gan %c | %d tuoi\n", a[i].HoTen,a[i].Benh,a[i].Tuoi);
        if (a[i].Benh == 'A' || a[i].Benh == 'B') { s += a[i].Tuoi; d++; }
    }
    int okA = ghiTheoBenh("BenhA.txt",a,n,'A');
    int okB = ghiTheoBenh("BenhB.txt",a,n,'B');
    int okC = ghiTheoBenh("BenhC.txt",a,n,'C');
    if (d) printf("Tuoi trung binh cua nhom A hoac B: %.2f\n", s/d);
    else puts("Khong co benh nhan nhom A hoac B de tinh tuoi trung binh.");
    free(a);
    return okA && okB && okC ? 0 : 1;
}

