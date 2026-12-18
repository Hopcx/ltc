#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int den, di; } Tau;

Tau *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    if (fscanf(f, "%d", n) != 1 || *n <= 0) { fclose(f); return NULL; }
    Tau *a = malloc(*n * sizeof(Tau));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++)
        if (fscanf(f, "%d %d", &a[i].den, &a[i].di) != 2 || a[i].den <= 0 || a[i].di < a[i].den) {
            fclose(f); free(a); return NULL;
        }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    Tau *a = docDS("Ga.txt", &n);
    if (!a) return 1;
    double s = 0;
    printf("Danh sach %d doan tau:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Tau %d: gio den %d, gio di %d\n", i+1, a[i].den, a[i].di);
        s += a[i].di-a[i].den;
    }
    printf("So gio do tai ga trung binh: %.2f gio\n", s/n);
    for (int i = 1; i < n; i++)
        for (int j = n-1; j >= i; j--)
            if (a[j-1].di > a[j].di) { Tau t = a[j-1]; a[j-1] = a[j]; a[j] = t; }

    FILE *out = fopen("NhaGa.txt", "w");
    if (!out) { free(a); return 1; }
    fprintf(out, "%d\n", n);
    for (int i = 0; i < n; i++) fprintf(out, "%d %d\n", a[i].den, a[i].di);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    free(a);
    return ok ? 0 : 1;
}

