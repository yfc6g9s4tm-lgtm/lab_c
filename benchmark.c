#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "benchmark.h"
#include "sort.h"
#include "fileio.h"

void run_benchmark(void) {
    /* Более пяти размеров массива для построения графика. */
    int sizes[] = {100, 500, 1000, 2000, 4000, 8000};
    int count_sizes = (int)(sizeof(sizes) / sizeof(sizes[0]));

    FILE *csv = fopen("benchmark.csv", "w");
    if (csv == NULL) {
        printf("Не удалось создать benchmark.csv\n");
        return;
    }

    fprintf(csv, "size,insertion_seconds,merge_seconds\n");
    srand((unsigned int)time(NULL));

    printf("Размер | Вставки (сек.) | Слияние (сек.)\n");
    printf("-----------------------------------------\n");

    for (int s = 0; s < count_sizes; s++) {
        int n = sizes[s];
        int *original = malloc(n * sizeof(int));
        int *a = malloc(n * sizeof(int));
        int *b = malloc(n * sizeof(int));

        if (original == NULL || a == NULL || b == NULL) {
            printf("Не удалось выделить память.\n");
            free(original);
            free(a);
            free(b);
            fclose(csv);
            return;
        }

        for (int i = 0; i < n; i++)
            original[i] = rand() % 100000;

        /* Сохраняем тестовые данные в отдельный файл. */
        char filename[64];
        snprintf(filename, sizeof(filename), "test_%d.txt", n);
        write_numbers(filename, original, n);

        for (int i = 0; i < n; i++) {
            a[i] = original[i];
            b[i] = original[i];
        }

        clock_t start = clock();
        insertion_sort(a, n);
        clock_t finish = clock();
        double insertion_time = (double)(finish - start) / CLOCKS_PER_SEC;

        start = clock();
        merge_sort(b, n);
        finish = clock();
        double merge_time = (double)(finish - start) / CLOCKS_PER_SEC;

        fprintf(csv, "%d,%.8f,%.8f\n", n, insertion_time, merge_time);
        printf("%6d | %13.6f | %13.6f\n", n, insertion_time, merge_time);

        free(original);
        free(a);
        free(b);
    }

    fclose(csv);
    printf("\nРезультаты записаны в benchmark.csv\n");
    printf("Тестовые файлы test_*.txt также созданы.\n");
}
