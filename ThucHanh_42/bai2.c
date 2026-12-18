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

typedef struct { char ht[256], clb[256]; char mon; double diem; } VDV;

VDV *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    char b[256], du;
    if (!docDong(f, b, sizeof b) || sscanf(b, "%d %c", n, &du) != 1 || *n < 0) {
        fclose(f); return NULL;
    }
    VDV *a = malloc((*n ? *n : 1) * sizeof(VDV));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++) {
        if (!docDong(f, a[i].ht, sizeof a[i].ht) ||
            !docDong(f, b, sizeof b) ||
            sscanf(b, " %c %c", &a[i].mon, &du) != 1 || a[i].mon < 'A' || a[i].mon > 'C' ||
            !docDong(f, b, sizeof b) ||
            sscanf(b, "%lf %c", &a[i].diem, &du) != 1 ||
            !isfinite(a[i].diem) || a[i].diem < 0 || a[i].diem > 100 ||
            !docDong(f, a[i].clb, sizeof a[i].clb)) {
            fclose(f); free(a); return NULL;
        }
    }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    VDV *a = docDS("input.txt", &n);
    if (!a) return 1;
    for (int i = 1; i < n; i++)
        for (int j = n-1; j >= i; j--)
            if (a[j-1].mon > a[j].mon) { VDV t = a[j-1]; a[j-1] = a[j]; a[j] = t; }
    if (n) {
        double min = a[0].diem;
        for (int i = 1; i < n; i++) if (a[i].diem < min) min = a[i].diem;
        printf("Van dong vien co diem thap nhat (%g diem):\n", min);
        for (int i = 0; i < n; i++)
            if (a[i].diem == min) printf("%s | Mon %c | %s\n", a[i].ht, a[i].mon, a[i].clb);
    } else puts("Danh sach rong.");
    FILE *out = fopen("output.txt", "w");
    if (!out) { free(a); return 1; }
    fprintf(out, "%d\n", n);
    for (int i = 0; i < n; i++)
        fprintf(out, "%s\n%c\n%.17g\n%s\n", a[i].ht, a[i].mon, a[i].diem, a[i].clb);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    if (ok) puts("Da ghi danh sach theo mon vao output.txt.");
    free(a);
    return ok ? 0 : 1;
}

