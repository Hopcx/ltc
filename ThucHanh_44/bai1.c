#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    double x;
    double y;
} Diem;

int docDiem(const char *tenTep, Diem **danhSach, int *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }
    if (fscanf(f, "%d", n) != 1 || *n < 0 ||
        (size_t)*n > SIZE_MAX / sizeof(Diem)) {
        fprintf(stderr, "So diem khong hop le.\n");
        fclose(f);
        return 0;
    }

    Diem *a = NULL;
    if (*n > 0) {
        a = malloc((size_t)*n * sizeof *a);
        if (a == NULL) {
            fprintf(stderr, "Khong du bo nho de doc day diem.\n");
            fclose(f);
            return 0;
        }
    }
    for (int i = 0; i < *n; ++i) {
        if (fscanf(f, "%lf %lf", &a[i].x, &a[i].y) != 2 ||
            !isfinite(a[i].x) || !isfinite(a[i].y)) {
            fprintf(stderr, "Toa do diem thu %d khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    *danhSach = a;
    return 1;
}

int timDiemXaGocNhat(const Diem *a, int n, double *khoangCach) {
    int viTri = -1;
    for (int i = 0; i < n; ++i) {
        double d = hypot(a[i].x, a[i].y);
        if (viTri < 0 || d > *khoangCach) {
            viTri = i;
            *khoangCach = d;
        }
    }
    return viTri;
}

int thuocGocPhanTuII(Diem d) {
    return d.x < 0 && d.y > 0;
}

int trungBinhDoanGocPhanTuII(const Diem *a, int n, double *trungBinh) {
    double tong = 0;
    uintmax_t soDoan = 0;
    /* Goc phan tu II la mien loi, nen chi can kiem tra hai dau mut. */
    for (int i = 0; i < n; ++i) {
        if (!thuocGocPhanTuII(a[i])) {
            continue;
        }
        for (int j = i + 1; j < n; ++j) {
            if (thuocGocPhanTuII(a[j])) {
                tong += hypot(a[i].x - a[j].x, a[i].y - a[j].y);
                ++soDoan;
            }
        }
    }
    if (soDoan == 0) {
        return 0;
    }
    *trungBinh = tong / soDoan;
    return 1;
}

int main(void) {
    char tenTep[512];
    printf("Nhap ten tep toa do: ");
    if (fgets(tenTep, sizeof tenTep, stdin) == NULL ||
        (strchr(tenTep, '\n') == NULL && !feof(stdin))) {
        fprintf(stderr, "Ten tep khong hop le.\n");
        return EXIT_FAILURE;
    }
    tenTep[strcspn(tenTep, "\r\n")] = '\0';

    Diem *a;
    int n;
    if (!docDiem(tenTep, &a, &n)) {
        return EXIT_FAILURE;
    }

    double khoangCach;
    int viTri = timDiemXaGocNhat(a, n, &khoangCach);
    if (viTri >= 0) {
        printf("Diem xa goc O(0, 0) nhat: A%d (%g, %g), khoang cach = %g\n",
               viTri + 1, a[viTri].x, a[viTri].y, khoangCach);
    } else {
        puts("Day diem rong.");
    }

    double trungBinh;
    if (trungBinhDoanGocPhanTuII(a, n, &trungBinh)) {
        printf("Do dai trung binh cac doan trong goc phan tu II: %g\n", trungBinh);
    } else {
        puts("Khong co doan nao trong goc phan tu II.");
    }
    free(a);
    return EXIT_SUCCESS;
}
