#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

//заполнение массива
double* full_elements(double* first_ar, int n);
//удвоение элементов
double* udv_elem(double* first_ar, int n);
//печать массива
int print_ar(double* ar, int n);
//сумма модулей
double module_sum(double* first_ar, int n);
//элементы меньше среднего
int srp(double* first_ar, int n);

int main() {
    setlocale(LC_CTYPE, ".UTF8");

    //исходный массив
    double* first_ar;
    //новый массив
    double* new_ar;
    //количество элементов
    int n;
    //сумма модулей
    double r;

    printf("Введите количество элементов n\n");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Ошибка ввода\n");
        return 1;
    }

    first_ar = (double*)malloc(n * sizeof(double));
    if (first_ar == NULL) {
        printf("Ошибка памяти\n");
        return 1;
    }

    if (full_elements(first_ar, n) == NULL) {
        printf("Ошибка ввода\n");
        free(first_ar);
        return 1;
    }

    printf("Исходный массив\n");
    print_ar(first_ar, n);

    new_ar = udv_elem(first_ar, n);
    if (new_ar == NULL) {
        printf("Ошибка памяти\n");
        free(first_ar);
        return 1;
    }

    printf("Новый массив\n");
    print_ar(new_ar, n);

    r = module_sum(first_ar, n);
    if (r == -1) printf("Отрицательных нет\n");
    else printf("Сумма модулей %.2lf\n", r);

    srp(first_ar, n);
    printf("После замены\n");
    print_ar(first_ar, n);

    free(first_ar);
    free(new_ar);

    return 0;
}

double* full_elements(double* first_ar, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        printf("a[%d] = ", i);
        if (scanf("%lf", &first_ar[i]) != 1) return NULL;
    }

    return first_ar;
}

double* udv_elem(double* first_ar, int n)
{
    double* new_ar;
    int i;

    new_ar = (double*)malloc(n * sizeof(double));
    if (new_ar == NULL) return NULL;

    for (i = 0; i < n; i++) new_ar[i] = first_ar[i] * 2;

    return new_ar;
}

int print_ar(double* ar, int n)
{
    int i;

    for (i = 0; i < n; i++) printf("a[%d] = %.2lf\n", i, ar[i]);

    return n;
}

double module_sum(double* first_ar, int n)
{
    int i, k = -1;
    double s = 0;

    for (i = 0; i < n; i++) {
        if (first_ar[i] < 0) {
            k = i;
            break;
        }
    }

    if (k == -1) return -1;

    for (i = k + 1; i < n; i++) {
        if (first_ar[i] < 0) s = s - first_ar[i];
        else s = s + first_ar[i];
    }

    return s;
}

int srp(double* first_ar, int n)
{
    int i;
    double s = 0, sr;

    if (n <= 0) return -1;

    for (i = 0; i < n; i++) s = s + first_ar[i];

    sr = s / n;

    for (i = 0; i < n; i++)
        if (first_ar[i] < sr) first_ar[i] = sr + first_ar[i];

    return 0;
}
