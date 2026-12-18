#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Doc cac he so a0, a1, ..., an den het tep. */
double *docDaThuc(const char *tenTep, size_t *soHeSo) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return NULL;
    }

    double *a = NULL;
    size_t n = 0, sucChua = 0;
    double heSo;
    int ketQua;
    while ((ketQua = fscanf(f, "%lf", &heSo)) == 1 && isfinite(heSo)) {
        if (n == sucChua) {
            size_t moi = sucChua == 0 ? 8 : sucChua * 2;
            double *p = NULL;
            if (moi > sucChua && moi <= SIZE_MAX / sizeof *a) {
                p = realloc(a, moi * sizeof *a);
            }
            if (p == NULL) {
                fprintf(stderr, "Khong du bo nho de doc da thuc.\n");
                free(a);
                fclose(f);
                return NULL;
            }
            a = p;
            sucChua = moi;
        }
        a[n++] = heSo;
    }

    int loiDoc = ferror(f);
    fclose(f);
    if (ketQua != EOF || loiDoc || n == 0) {
        fprintf(stderr, "Tep phai chua mot day he so thuc hop le.\n");
        free(a);
        return NULL;
    }
    *soHeSo = n;
    return a;
}

double tinhGiaTri(const double *a, size_t n, double x) {
    double giaTri = a[n - 1];
    for (size_t i = n - 1; i > 0; --i) {
        giaTri = giaTri * x + a[i - 1];
    }
    return giaTri;
}

void inHeSoDaoHamCong2025(const double *a, size_t n) {
    /* He so cua x^(i - 1) trong P'(x) la i * a[i]. */
    double hangSo = 2025.0;
    if (n > 1) {
        hangSo += a[1];
    }
    printf("He so 2025 + P'(x): %g", hangSo);
    while (n > 2 && a[n - 1] == 0.0) {
        --n;
    }
    for (size_t i = 2; i < n; ++i) {
        printf(" %g", (double)i * a[i]);
    }
    putchar('\n');
}

int main(void) {
    char tenTep[512];
    printf("Nhap ten tep he so: ");
    if (fgets(tenTep, sizeof tenTep, stdin) == NULL ||
        (strchr(tenTep, '\n') == NULL && !feof(stdin))) {
        fprintf(stderr, "Ten tep khong hop le.\n");
        return EXIT_FAILURE;
    }
    tenTep[strcspn(tenTep, "\r\n")] = '\0';

    size_t n;
    double *a = docDaThuc(tenTep, &n);
    if (a == NULL) {
        return EXIT_FAILURE;
    }
    printf("He so P(x):");
    for (size_t i = 0; i < n; ++i) {
        printf(" %g", a[i]);
    }
    putchar('\n');

    double d1, d2;
    printf("Nhap d1 va d2: ");
    if (scanf("%lf %lf", &d1, &d2) != 2 || !isfinite(d1) || !isfinite(d2)) {
        fprintf(stderr, "Can nhap hai so thuc hop le.\n");
        free(a);
        return EXIT_FAILURE;
    }

    double p1 = tinhGiaTri(a, n, d1);
    double p2 = tinhGiaTri(a, n, d2);
    if (p2 == 0.0) {
        puts("P(d2) = 0, khong tinh duoc P(d1)/P(d2).");
    } else {
        printf("P(%g)/P(%g) = %g\n", d1, d2, p1 / p2);
    }
    inHeSoDaoHamCong2025(a, n);
    free(a);
    return EXIT_SUCCESS;
}
