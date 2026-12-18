#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double x;
    double y;
} Diem;

Diem *docDiem(const char *tenTep, int *n) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return NULL;
    }

    if (fscanf(f, "%d", n) != 1 || *n <= 0 ||
        (size_t)*n > SIZE_MAX / sizeof(Diem)) {
        fprintf(stderr, "So diem khong hop le.\n");
        fclose(f);
        return NULL;
    }

    Diem *a = malloc((size_t)*n * sizeof *a);
    if (a == NULL) {
        fprintf(stderr, "Khong du bo nho de doc day diem.\n");
        fclose(f);
        return NULL;
    }

    for (int i = 0; i < *n; ++i) {
        if (fscanf(f, "%lf %lf", &a[i].x, &a[i].y) != 2 ||
            !isfinite(a[i].x) || !isfinite(a[i].y)) {
            fprintf(stderr, "Toa do cua diem %d khong hop le.\n", i + 1);
            free(a);
            fclose(f);
            return NULL;
        }
    }
    fclose(f);
    return a;
}

void inDiem(const Diem *a, int n) {
    for (int i = 0; i < n; ++i) {
        printf("A%d = (%g, %g)\n", i + 1, a[i].x, a[i].y);
    }
}

double khoangCach(Diem a, Diem b) {
    return hypot(a.x - b.x, a.y - b.y);
}

double doDaiGapKhuc(const Diem *a, int n) {
    double tong = 0;
    for (int i = n - 1; i > 0; --i) {
        tong += khoangCach(a[i], a[i - 1]);
    }
    return tong;
}

int ghiDiemGanNhat(const char *tenTep, const Diem *a, int n, Diem moc) {
    double ganNhat = khoangCach(a[0], moc);
    for (int i = 1; i < n; ++i) {
        double d = khoangCach(a[i], moc);
        if (d < ganNhat) {
            ganNhat = d;
        }
    }

    FILE *f = fopen(tenTep, "w");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int ok = 1;
    for (int i = 0; i < n; ++i) {
        double d = khoangCach(a[i], moc);
        /* Chap nhan sai so tuong doi nho khi so sanh hai khoang cach. */
        if (d == ganNhat || d - ganNhat <= 8 * DBL_EPSILON * ganNhat) {
            if (fprintf(f, "%.*g %.*g\n", DBL_DECIMAL_DIG, a[i].x,
                        DBL_DECIMAL_DIG, a[i].y) < 0) {
                ok = 0;
                break;
            }
        }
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
    Diem *a = docDiem("Diem.txt", &n);
    if (a == NULL) {
        return EXIT_FAILURE;
    }

    inDiem(a, n);
    printf("Do dai duong gap khuc: %g\n", doDaiGapKhuc(a, n));

    Diem moc;
    printf("Nhap xA va yA: ");
    if (scanf("%lf %lf", &moc.x, &moc.y) != 2 ||
        !isfinite(moc.x) || !isfinite(moc.y)) {
        fprintf(stderr, "Can nhap hai toa do la so thuc.\n");
        free(a);
        return EXIT_FAILURE;
    }

    int ok = ghiDiemGanNhat("DiemGan.txt", a, n, moc);
    free(a);
    if (!ok) {
        return EXIT_FAILURE;
    }
    puts("Da ghi cac diem gan nhat vao DiemGan.txt.");
    return EXIT_SUCCESS;
}
