#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

//заполнение массива с клавиатуры
double* full_elements(double* a, int n);
//новый массив: удвоить каждый элемент
double* calc_elements(double* a, int n);
//печать массива
int put_elements(double* a, int n);
//сумма модулей после первого отрицательного
double mods(double* a, int n);
//элементы меньше среднего заменить на среднее плюс сам элемент
int srp(double* a, int n);

int main() {
    setlocale(LC_CTYPE, ".UTF8");

    //исходный массив
    double* a;
    //новый массив
    double* b;
    //количество элементов
    int n;
    //сумма модулей
    double r;

    printf("Введите количество элементов n\n");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Ошибка ввода\n");
        return 1;
    }

    a = (double*)malloc(n * sizeof(double));
    if (a == NULL) {
        printf("Ошибка памяти\n");
        return 1;
    }

    if (full_elements(a, n) == NULL) {
        printf("Ошибка ввода\n");
        free(a);
        return 1;
    }

    printf("Исходный массив:\n");
    put_elements(a, n);

    b = calc_elements(a, n);
    if (b == NULL) {
        printf("Ошибка памяти\n");
        free(a);
        return 1;
    }

    printf("Новый массив:\n");
    put_elements(b, n);

    r = mods(a, n);
    if (r == -1) printf("Отрицательных нет\n");
    else printf("Сумма модулей: %.2lf\n", r);

    srp(a, n);
    printf("После замены:\n");
    put_elements(a, n);

    free(a);
    free(b);

    return 0;
}

//заполнение массива
double* full_elements(double* a, int n)
{
    //счётчик
    int i;

    for (i = 0; i < n; i++) {
        printf("a[%d] = ", i);
        if (scanf("%lf", &a[i]) != 1) return NULL;
    }

    return a;
}

//новый массив: удвоить каждый элемент
double* calc_elements(double* a, int n)
{
    //новый массив
    double* b;
    //счётчик
    int i;

    b = (double*)malloc(n * sizeof(double));
    if (b == NULL) return NULL;

    for (i = 0; i < n; i++) b[i] = a[i] * 2;

    return b;
}

//печать массива
int put_elements(double* a, int n)
{
    //счётчик
    int i;

    for (i = 0; i < n; i++) printf("a[%d] = %.2lf\n", i, a[i]);

    return n;
}

//сумма модулей после первого отрицательного
double mods(double* a, int n)
{
    //счётчик
    int i;
    //индекс первого отрицательного
    int k = -1;
    //сумма модулей
    double s = 0;

    for (i = 0; i < n; i++) {
        if (a[i] < 0) {
            k = i;
            break;
        }
    }

    if (k == -1) return -1;

    for (i = k + 1; i < n; i++) {
        if (a[i] < 0) s = s - a[i];
        else s = s + a[i];
    }

    return s;
}

//элементы меньше среднего заменить на среднее плюс сам элемент
int srp(double* a, int n)
{
    //счётчик
    int i;
    //сумма элементов
    double s = 0;
    //среднее
    double sr;

    if (n <= 0) return -1;

    for (i = 0; i < n; i++) s = s + a[i];

    sr = s / n;

    for (i = 0; i < n; i++)
        if (a[i] < sr) a[i] = sr + a[i];

    return 0;
}
