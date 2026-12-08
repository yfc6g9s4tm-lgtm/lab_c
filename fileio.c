#include <stdio.h>
#include <stdlib.h>
#include "fileio.h"

int read_numbers(const char *filename, int **array, int *size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL)
        return 0;

    int capacity = 10;
    int count = 0;
    int value;

    int *numbers = malloc(capacity * sizeof(int));
    if (numbers == NULL) {
        fclose(file);
        return 0;
    }

    while (fscanf(file, "%d", &value) == 1) {
        if (count == capacity) {
            capacity *= 2;
            int *new_numbers = realloc(numbers, capacity * sizeof(int));
            if (new_numbers == NULL) {
                free(numbers);
                fclose(file);
                return 0;
            }
            numbers = new_numbers;
        }

        numbers[count++] = value;
    }

    fclose(file);
    *array = numbers;
    *size = count;
    return 1;
}

int write_numbers(const char *filename, const int array[], int size) {
    FILE *file = fopen(filename, "w");
    if (file == NULL)
        return 0;

    for (int i = 0; i < size; i++)
        fprintf(file, "%d ", array[i]);

    fprintf(file, "\n");
    fclose(file);
    return 1;
}
