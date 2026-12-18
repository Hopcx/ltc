/* De 2 - Cau 1: Ma tran nguyen vuong (matrix.txt) */
#include <stdio.h>
#include <stdlib.h>

int **docMaTran(const char *ten, int *n) {
    FILE *f = fopen(ten, "r");
    if (!f) return NULL;
    fscanf(f, "%d", n);
    int **a = (int **)malloc(*n * sizeof(int *));
    for (int i = 0; i < *n; i++) {
        a[i] = (int *)malloc(*n * sizeof(int));
        for (int j = 0; j < *n; j++) fscanf(f, "%d", &a[i][j]);
    }
    fclose(f);
    return a;
}

void inMaTran(int **a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%5d", a[i][j]);
        printf("\n");
    }
}

/* Phan tu duoi duong cheo phu: i + j > n - 1 */
int trungBinhDuoiCheoPhuChia5(int **a, int n, double *tb) {
    long tong = 0; int d = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i + j > n - 1 && a[i][j] % 5 == 0) { tong += a[i][j]; d++; }
    if (d == 0) return 0;
    *tb = (double)tong / d;
    return 1;
}

void maxLeTungCot(int **a, int n) {
    for (int j = 0; j < n; j++) {
        int co = 0, mx = 0;
        for (int i = 0; i < n; i++)
            if (a[i][j] % 2 != 0 && (!co || a[i][j] > mx)) { mx = a[i][j]; co = 1; }
        if (co) printf("  Cot %d: max le = %d\n", j + 1, mx);
        else printf("  Cot %d: khong co phan tu le\n", j + 1);
    }
}

int main(void) {
    int n;
    int **a = docMaTran("matrix.txt", &n);
    if (!a) { printf("Khong mo duoc matrix.txt\n"); return 1; }
    printf("Ma tran vuong cap %d:\n", n);
    inMaTran(a, n);

    double tb;
    if (trungBinhDuoiCheoPhuChia5(a, n, &tb))
        printf("Trung binh cong cac phan tu duoi duong cheo phu va chia het cho 5: %.3f\n", tb);
    else printf("Khong co phan tu nao duoi duong cheo phu chia het cho 5\n");

    printf("Max cac phan tu le cua tung cot:\n");
    maxLeTungCot(a, n);

    for (int i = 0; i < n; i++) free(a[i]);
    free(a);
    return 0;
}
