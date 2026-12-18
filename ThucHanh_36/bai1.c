#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gioDen;
    int gioDi;
} Tau;

Tau *docDanhSach(const char *tenTep, int *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return NULL;
    }
    if (fscanf(f, "%d", n) != 1 || *n <= 0 ||
        (size_t)*n > SIZE_MAX / sizeof(Tau)) {
        fprintf(stderr, "So doan tau khong hop le.\n");
        fclose(f);
        return NULL;
    }

    Tau *a = malloc((size_t)*n * sizeof *a);
    if (a == NULL) {
        fprintf(stderr, "Khong du bo nho de doc danh sach tau.\n");
        fclose(f);
        return NULL;
    }
    for (int i = 0; i < *n; ++i) {
        if (fscanf(f, "%d %d", &a[i].gioDen, &a[i].gioDi) != 2 ||
            a[i].gioDen <= 0 || a[i].gioDi < a[i].gioDen) {
            fprintf(stderr, "Gio den hoac gio di khong hop le o tau %d.\n", i + 1);
            free(a);
            fclose(f);
            return NULL;
        }
    }
    fclose(f);
    return a;
}

void inDanhSach(const Tau *a, int n) {
    for (int i = 0; i < n; ++i) {
        printf("Tau %d: gio den %d, gio di %d\n", i + 1, a[i].gioDen, a[i].gioDi);
    }
}

double tinhGioDoTrungBinh(const Tau *a, int n) {
    double tong = 0;
    for (int i = 0; i < n; ++i) {
        tong += a[i].gioDi - a[i].gioDen;
    }
    return tong / n;
}

/* Sap xep chen theo gio di, giu thu tu nhap khi cung gio di. */
void sapXepTheoGioDi(Tau *a, int n) {
    for (int i = 1; i < n; ++i) {
        Tau tau = a[i];
        int j = i;
        while (j > 0 && a[j - 1].gioDi > tau.gioDi) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = tau;
    }
}

int ghiDanhSach(const char *tenTep, const Tau *a, int n) {
    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = fprintf(f, "%d\n", n) >= 0;
    for (int i = 0; i < n && ok; ++i) {
        ok = fprintf(f, "%d %d\n", a[i].gioDen, a[i].gioDi) >= 0;
    }
    if (fclose(f) != 0) {
        ok = 0;
    }
    if (!ok) {
        fprintf(stderr, "Loi khi ghi %s.\n", tenTep);
    }
    return ok;
}

int main(void) {
    int n;
    Tau *a = docDanhSach("Ga.txt", &n);
    if (a == NULL) {
        return EXIT_FAILURE;
    }

    printf("Danh sach %d doan tau:\n", n);
    inDanhSach(a, n);
    printf("So gio do tai ga trung binh: %.2f gio\n", tinhGioDoTrungBinh(a, n));

    sapXepTheoGioDi(a, n);
    int ok = ghiDanhSach("NhaGa.txt", a, n);
    free(a);
    if (!ok) {
        return EXIT_FAILURE;
    }
    puts("Da ghi lich tau tang dan theo gio di vao NhaGa.txt.");
    return EXIT_SUCCESS;
}
