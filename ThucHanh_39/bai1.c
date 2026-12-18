#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int bac;
    double *heSo;
} DaThuc;

/* heSo[i] la he so cua x^i. */
int docDaThuc(const char *tenTep, DaThuc *p) {
    FILE *f = fopen(tenTep, "r");
    if (f == NULL) {
        perror(tenTep);
        return 0;
    }

    int bac;
    if (fscanf(f, "%d", &bac) != 1 || bac < 0) {
        fprintf(stderr, "Bac da thuc khong hop le trong %s.\n", tenTep);
        fclose(f);
        return 0;
    }

    size_t soHeSo = (size_t)bac + 1;
    double *heSo = calloc(soHeSo, sizeof *heSo);
    if (heSo == NULL) {
        fprintf(stderr, "Khong du bo nho de doc %s.\n", tenTep);
        fclose(f);
        return 0;
    }

    for (size_t i = 0; i < soHeSo; ++i) {
        if (fscanf(f, "%lf", &heSo[i]) != 1) {
            fprintf(stderr, "Thieu hoac sai he so cua x^%zu trong %s.\n", i, tenTep);
            free(heSo);
            fclose(f);
            return 0;
        }
    }

    fclose(f);
    p->bac = bac;
    p->heSo = heSo;
    return 1;
}

void inHeSo(const char *nhan, DaThuc p) {
    printf("%s:", nhan);
    for (size_t i = 0; i <= (size_t)p.bac; ++i) {
        printf(" %g", p.heSo[i]);
    }
    putchar('\n');
}

double tinhGiaTri(DaThuc p, double x) {
    double giaTri = 0;
    for (int i = p.bac; i >= 0; --i) {
        giaTri = giaTri * x + p.heSo[i];
    }
    return giaTri;
}

DaThuc congDaThuc(DaThuc p, DaThuc q) {
    DaThuc tong;
    tong.bac = p.bac > q.bac ? p.bac : q.bac;
    tong.heSo = calloc((size_t)tong.bac + 1, sizeof *tong.heSo);
    if (tong.heSo == NULL) {
        return tong;
    }

    for (size_t i = 0; i <= (size_t)p.bac; ++i) {
        tong.heSo[i] += p.heSo[i];
    }
    for (size_t i = 0; i <= (size_t)q.bac; ++i) {
        tong.heSo[i] += q.heSo[i];
    }
    while (tong.bac > 0 && tong.heSo[tong.bac] == 0) {
        --tong.bac;
    }
    return tong;
}

int main(void) {
    DaThuc p = {0}, q = {0};
    if (!docDaThuc("dathuc_P.txt", &p) || !docDaThuc("dathuc_Q.txt", &q)) {
        free(p.heSo);
        return EXIT_FAILURE;
    }

    inHeSo("He so P(x)", p);
    inHeSo("He so Q(x)", q);

    double d1, d2;
    printf("Nhap d1 va d2: ");
    if (scanf("%lf %lf", &d1, &d2) != 2) {
        fprintf(stderr, "Can nhap hai so thuc.\n");
        free(p.heSo);
        free(q.heSo);
        return EXIT_FAILURE;
    }

    printf("P(%g) + Q(%g) = %g\n", d1, d2, tinhGiaTri(p, d1) + tinhGiaTri(q, d2));
    DaThuc tong = congDaThuc(p, q);
    free(p.heSo);
    free(q.heSo);
    if (tong.heSo == NULL) {
        fprintf(stderr, "Khong du bo nho de tinh tong hai da thuc.\n");
        return EXIT_FAILURE;
    }

    inHeSo("He so P(x) + Q(x)", tong);
    free(tong.heSo);
    return EXIT_SUCCESS;
}
