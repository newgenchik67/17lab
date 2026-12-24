#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

int main(void) {
    int m, n;
    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, "RUS");
    printf("Введите m (размер a будет m + 1): ");
    if (scanf("%d", &m) != 1 || m < 0) {
        return 1;
    }
    printf("Введите n (размер c будет n + 1): ");
    if (scanf("%d", &n) != 1 || n < 0) {
        return 1;
    }

    int len_a = m + 1;
    int len_c = n + 1;
    int frac_c_len = len_c < 30 ? len_c : 30;
    int len_d = len_a + len_c + len_a + frac_c_len;

    double* a = malloc((size_t)len_a * sizeof(*a));
    double* c = malloc((size_t)len_c * sizeof(*c));
    double* d = malloc((size_t)len_d * sizeof(*d));

    if (!a || !c || !d) {
        free(a);
        free(c);
        free(d);
        return 1;
    }
    printf("Введите %d элементов массива a:\n", len_a);
    for (int i = 0; i < len_a; i++) {
        if (scanf("%lf", &a[i]) != 1) {
            free(a);
            free(c);
            free(d);
            return 1;
        }
    }
    printf("Введите %d элементов массива c:\n", len_c);
    for (int i = 0; i < len_c; i++) {
        if (scanf("%lf", &c[i]) != 1) {
            free(a);
            free(c);
            free(d);
            return 1;
        }
    }
    int idx = 0;
    for (int i = 0; i < len_a; i++) {
        double int_part;
        d[idx++] = modf(a[i], &int_part);
    }
    for (int i = 0; i < len_c; i++) {
        d[idx++] = trunc(c[i]);
    }
    for (int i = 0; i < len_a; i++) {
        d[idx++] = trunc(a[i]);
    }

    for (int i = 0; i < frac_c_len; i++) {
        double int_part;
        d[idx++] = modf(c[i], &int_part);
    }
    printf("Массив d (k = %d):\n", len_d - 1);
    for (int i = 0; i < len_d; i++) {
        printf("d[%d] = %.6g\n", i, d[i]);
    }
    free(a);
    free(c);
    free(d);
    return 0;
}