#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char ten; int sl; } Doi;

Doi *docDS(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    if (fscanf(f, "%d", n) != 1 || *n <= 0) { fclose(f); return NULL; }
    Doi *a = malloc(*n * sizeof(Doi));
    if (!a) { fclose(f); return NULL; }
    for (int i = 0; i < *n; i++)
        if (fscanf(f, " %c %d", &a[i].ten, &a[i].sl) != 2 || a[i].ten < 'A' || a[i].ten > 'Z' || a[i].sl <= 0) {
            fclose(f); free(a); return NULL;
        }
    fclose(f);
    return a;
}

int main(void) {
    int n;
    Doi *a = docDS("Bong.txt", &n);
    if (!a) return 1;
    int mx = a[0].sl;
    printf("Danh sach %d doi bong:\n", n);
    for (int i = 0; i < n; i++) {
        printf("Doi %c: %d thanh vien\n", a[i].ten, a[i].sl);
        if (a[i].sl > mx) mx = a[i].sl;
    }
    printf("Cac doi dong thanh vien nhat (%d thanh vien):", mx);
    for (int i = 0; i < n; i++) if (a[i].sl == mx) printf(" %c", a[i].ten);
    putchar('\n');
    for (int i = 1; i < n; i++)
        for (int j = n-1; j >= i; j--)
            if (a[j-1].ten > a[j].ten) { Doi t = a[j-1]; a[j-1] = a[j]; a[j] = t; }

    FILE *out = fopen("DoiBong.txt", "w");
    if (!out) { free(a); return 1; }
    fprintf(out, "%d\n", n);
    for (int i = 0; i < n; i++) fprintf(out, "%c %d\n", a[i].ten, a[i].sl);
    int ok = !ferror(out);
    if (fclose(out) != 0) ok = 0;
    free(a);
    return ok ? 0 : 1;
}

