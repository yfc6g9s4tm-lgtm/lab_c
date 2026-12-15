#include <stdlib.h>
#include "sort.h"

/* Сортировка прямым включением (сортировка вставками). */
void insertion_sort(int array[], int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i]; // key число которое нужно вставить, i позиция текущего элемента, j позиция элемента слева от него//
        int j = i - 1;

        while (j >= 0 && array[j] > key) {// цикл идет, сдвинает элементы вправо, если они больше key//

            array[j + 1] = array[j]; // число ставится на место куда надо//
            j--;
        }

        array[j + 1] = key;
    }
}

/* Слияние двух уже отсортированных частей массива. */
static void merge(int array[], int left, int middle, int right) {
    int left_size = middle - left + 1;
    int right_size = right - middle;

    int *left_array = malloc(left_size * sizeof(int));
    int *right_array = malloc(right_size * sizeof(int));

    if (left_array == NULL || right_array == NULL) {
        free(left_array);
        free(right_array);
        return;
    }

    for (int i = 0; i < left_size; i++)
        left_array[i] = array[left + i];

    for (int i = 0; i < right_size; i++)
        right_array[i] = array[middle + 1 + i];

    int i = 0;
    int j = 0;
    int k = left;

    while (i < left_size && j < right_size) {
        if (left_array[i] <= right_array[j])
            array[k++] = left_array[i++];
        else
            array[k++] = right_array[j++];
    }

    while (i < left_size)
        array[k++] = left_array[i++];

    while (j < right_size)
        array[k++] = right_array[j++];

    free(left_array);
    free(right_array);
}

static void merge_sort_recursive(int array[], int left, int right) {
    if (left >= right)
        return;

    int middle = left + (right - left) / 2;

    merge_sort_recursive(array, left, middle);
    merge_sort_recursive(array, middle + 1, right);
    merge(array, left, middle, right);
}

void merge_sort(int array[], int size) {
    if (size > 1)
        merge_sort_recursive(array, 0, size - 1);
}
