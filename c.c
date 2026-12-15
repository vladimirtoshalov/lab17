#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

//заполнение массива с клавиатуры
double* full_elements(double* array, int size);
//новый массив: удвоить каждый элемент
double* calc_elements(double* array, int size);
//печать массива
int put_elements(double* array, int size);
//сумма модулей после первого отрицательного
double sum_after_negative(double* array, int size);
//элементы меньше среднего заменить на среднее плюс сам элемент
int replace_below_average(double* array, int size);

int main() {
    setlocale(LC_CTYPE, ".UTF8");

    //исходный массив
    double* array;
    //новый массив
    double* new_array;
    //количество элементов
    int size;
    //сумма модулей
    double sum;

    //ввод размера массива
    printf("Введите количество элементов n\n");
    if (scanf("%d", &size) != 1 || size < 1) {
        printf("Ошибка ввода\n");
        return 1;
    }

    //выделение памяти
    array = (double*)malloc(size * sizeof(double));
    if (array == NULL) {
        printf("Ошибка памяти\n");
        return 1;
    }

    //заполнение массива
    if (full_elements(array, size) == NULL) {
        printf("Ошибка ввода\n");
        free(array);
        return 1;
    }

    //вывод исходного массива
    printf("Исходный массив:\n");
    put_elements(array, size);

    //создание нового массива
    new_array = calc_elements(array, size);
    if (new_array == NULL) {
        printf("Ошибка памяти\n");
        free(array);
        return 1;
    }

    //вывод нового массива
    printf("Новый массив:\n");
    put_elements(new_array, size);

    //функция из ДЗ 13
    sum = sum_after_negative(array, size);
    if (sum == -1) printf("Отрицательных нет\n");
    else printf("Сумма модулей: %.2lf\n", sum);

    //функция из ДЗ 14
    replace_below_average(array, size);
    printf("После замены:\n");
    put_elements(array, size);

    //освобождение памяти
    free(array);
    free(new_array);

    return 0;
}

//заполнение массива
double* full_elements(double* array, int size)
{
    //счётчик
    int i;

    for (i = 0; i < size; i++) {
        printf("array[%d] = ", i);
        if (scanf("%lf", &array[i]) != 1) return NULL;
    }

    return array;
}

//новый массив: удвоить каждый элемент
double* calc_elements(double* array, int size)
{
    //новый массив
    double* new_array;
    //счётчик
    int i;

    new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) return NULL;

    for (i = 0; i < size; i++) new_array[i] = array[i] * 2;

    return new_array;
}

//печать массива
int put_elements(double* array, int size)
{
    //счётчик
    int i;

    for (i = 0; i < size; i++) printf("array[%d] = %.2lf\n", i, array[i]);

    return size;
}

//сумма модулей после первого отрицательного
double sum_after_negative(double* array, int size)
{
    //счётчик
    int i;
    //индекс первого отрицательного
    int negative_index = -1;
    //сумма модулей
    double sum = 0;

    for (i = 0; i < size; i++) {
        if (array[i] < 0) {
            negative_index = i;
            break;
        }
    }

    if (negative_index == -1) return -1;

    for (i = negative_index + 1; i < size; i++) {
        if (array[i] < 0) sum = sum - array[i];
        else sum = sum + array[i];
    }

    return sum;
}

//элементы меньше среднего заменить на среднее плюс сам элемент
int replace_below_average(double* array, int size)
{
    //счётчик
    int i;
    //сумма элементов
    double sum = 0;
    //среднее
    double average;

    if (size <= 0) return -1;

    for (i = 0; i < size; i++) sum = sum + array[i];

    average = sum / size;

    for (i = 0; i < size; i++)
        if (array[i] < average) array[i] = average + array[i];

    return 0;
}
