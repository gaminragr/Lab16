
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// ЗАДАНИЕ 1

// Заполнение массива значениями функции
double* full_elements(double *ptr_array, int size) {
    int i;
    double x;

    for (i = 0; i < size; i++) {
        if (size == 1) {
            x = 2.0;
        }
        else {
            x = 2.0 + 2.0 * i / (size - 1);
        }

        ptr_array[i] = pow(2.0, x) - 2.0 * x * x - 1.0;
    }

    return ptr_array;
}

// Вариант 4: поиск максимального элемента
// до позиции K включительно
double* calc_elements(double *ptr_array, int size, int k) {
    double *new_array;
    double max;
    int i;

    new_array = (double*)malloc(sizeof(double));

    if (new_array == NULL) {
        return NULL;
    }

    max = ptr_array[0];

    for (i = 1; i <= k; i++) {
        if (ptr_array[i] > max) {
            max = ptr_array[i];
        }
    }

    new_array[0] = max;

    return new_array;
}

// Вывод массива
int put_elements(double *ptr_array, int size) {
    int i;

    if (size == 0) {
        printf("Массив пуст.\n");
        return 0;
    }

    for (i = 0; i < size; i++) {
        printf("Элемент [%d] = %.6lf\n", i, ptr_array[i]);
    }

    return 0;
}


// ЗАДАНИЕ 2

// Заполнение массива случайными числами от -1 до 1
double* random_elements(double *ptr_array, int size) {
    int i;

    for (i = 0; i < size; i++) {
        ptr_array[i] = -1.0 + 2.0 * rand() / RAND_MAX;
    }

    return ptr_array;
}

// Вариант 4: удаление элементов, превышающих A
int delete_elements(double *ptr_array, int size, double A) {
    int i;
    int n = 0;

    for (i = 0; i < size; i++) {
        if (ptr_array[i] <= A) {
            ptr_array[n] = ptr_array[i];
            n++;
        }
    }

    return n;
}

// Вариант 4: вставка -999 после последнего отрицательного элемента
int insert_element(double **ptr_array, int size) {
    int i;
    int last_negative = -1;
    double *temp;

    // Поиск последнего отрицательного элемента
    for (i = 0; i < size; i++) {
        if ((*ptr_array)[i] < 0) {
            last_negative = i;
        }
    }

    if (last_negative == -1) {
        printf("Отрицательных элементов нет. Вставка невозможна.\n");
        return size;
    }

    // Увеличение размера массива
    temp = (double*)realloc(*ptr_array, (size + 1) * sizeof(double));

    if (temp == NULL) {
        printf("Ошибка выделения памяти.\n");
        return -1;
    }

    *ptr_array = temp;

    // Сдвиг элементов вправо
    for (i = size; i > last_negative + 1; i--) {
        (*ptr_array)[i] = (*ptr_array)[i - 1];
    }

    // Вставка числа -999
    (*ptr_array)[last_negative + 1] = -999;

    return size + 1;
}


// ГЛАВНАЯ ФУНКЦИЯ

int main() {
    srand((unsigned int)time(NULL));

    double *ptr_array;
    double *new_array;

    double *random_array;

    int size;
    int new_size;
    int random_size;
    int k;

    double A;

    // ЗАДАНИЕ 1

    printf("ЗАДАНИЕ 1. ДИНАМИЧЕСКИЙ МАССИВ\n");

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Ошибка размера массива.\n");
        return 1;
    }

    // Выделение памяти
    ptr_array = (double*)malloc(size * sizeof(double));

    if (ptr_array == NULL) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    // Заполнение массива
    full_elements(ptr_array, size);

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    // Ввод позиции K
    printf("\nВведите индекс K (от 0 до %d): ", size - 1);

    if (scanf("%d", &k) != 1 || k < 0 || k >= size) {
        printf("Ошибка индекса K.\n");
        free(ptr_array);
        return 1;
    }

    // Обработка массива
    new_array = calc_elements(ptr_array, size, k);

    if (new_array == NULL) {
        printf("Ошибка выделения памяти.\n");
        free(ptr_array);
        return 1;
    }

    printf("\nНовый массив после обработки:\n");
    put_elements(new_array, 1);

    // Освобождение памяти
    free(ptr_array);
    free(new_array);


    // ЗАДАНИЕ 2

    printf("\nЗАДАНИЕ 2. УДАЛЕНИЕ И ВСТАВКА ЭЛЕМЕНТОВ\n");

    printf("Введите размер второго массива: ");

    if (scanf("%d", &random_size) != 1 || random_size <= 0) {
        printf("Ошибка размера массива.\n");
        return 1;
    }

    // Выделение памяти
    random_array = (double*)malloc(random_size * sizeof(double));

    if (random_array == NULL) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    // Заполнение массива
    random_elements(random_array, random_size);

    printf("\nИсходный массив:\n");
    put_elements(random_array, random_size);

    // УДАЛЕНИЕ ЭЛЕМЕНТОВ, ПРЕВЫШАЮЩИХ A

    printf("\nВведите значение A: ");
    if (scanf("%lf", &A) != 1) {
        printf("Ошибка ввода.\n");
        free(random_array);
        return 1;
    }

    new_size = delete_elements(random_array, random_size, A);

    random_size = new_size;

    // Вывод после удаления
    printf("\nМассив после удаления элементов, превышающих A:\n");
    put_elements(random_array, random_size);

    // ВСТАВКА -999 ПОСЛЕ ПОСЛЕДНЕГО ОТРИЦАТЕЛЬНОГО

    new_size = insert_element(&random_array, random_size);

    if (new_size == -1) {
        printf("Не удалось выполнить вставку.\n");
        free(random_array);
        return 1;
    }

    random_size = new_size;

    printf("\nМассив после вставки числа -999:\n");
    put_elements(random_array, random_size);

    // Освобождение памяти
    free(random_array);

    return 0;
}
