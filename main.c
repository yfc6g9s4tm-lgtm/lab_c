#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include "sort.h"
#include "fileio.h"
#include "benchmark.h"

#define INPUT_FILE "input.txt"
#define SORTED_FILE "sorted.txt"

static void print_array(const char *message, const int array[], int size) {
    printf("%s", message);
    for (int i = 0; i < size; i++)
        printf("%d ", array[i]);
    printf("\n");
}

static int read_from_keyboard(int **array, int *size) {
    char line[10000];

    printf("Введите целые числа через пробел:\n");

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    int capacity = 10;
    int count = 0;
    int *numbers = malloc(capacity * sizeof(int));

    if (numbers == NULL)
        return 0;

    char *token = strtok(line, " \t\n");

    while (token != NULL) {
        char *end;
        long value = strtol(token, &end, 10);

        if (*end != '\0') {
            printf("Ошибка: '%s' не является целым числом.\n", token);
            free(numbers);
            return 0;
        }

        if (count == capacity) {
            capacity *= 2;
            int *new_numbers = realloc(numbers, capacity * sizeof(int));
            if (new_numbers == NULL) {
                free(numbers);
                return 0;
            }
            numbers = new_numbers;
        }

        numbers[count++] = (int)value;
        token = strtok(NULL, " \t\n");
    }

    if (count == 0) {
        free(numbers);
        printf("Вы не ввели числа.\n");
        return 0;
    }

    *array = numbers;
    *size = count;
    return 1;
}

static void process_numbers(const int *numbers, int size,
                            const char *sorted_filename) {
    /* Создаём стек и помещаем в него все введённые числа. */
    Stack stack;
    stack_init(&stack);

    for (int i = 0; i < size; i++)
        stack_push(&stack, numbers[i]);

    printf("В стек добавлено чисел: %d\n", stack.size);

    /* Копируем содержимое стека в массив для сортировки. */
    int *sorted = malloc(size * sizeof(int));
    if (sorted == NULL) {
        printf("Ошибка выделения памяти.\n");
        stack_free(&stack);
        return;
    }

    for (int i = 0; i < size; i++)
        sorted[i] = stack.data[i];

    print_array("Исходный ряд: ", numbers, size);

    insertion_sort(sorted, size);
    print_array("После сортировки вставками: ", sorted, size);

    if (write_numbers(sorted_filename, sorted, size))
        printf("Отсортированный ряд записан в файл %s\n", sorted_filename);
    else
        printf("Не удалось записать отсортированный ряд.\n");

    free(sorted);
    stack_free(&stack);
}

int main(int argc, char *argv[]) {
    int *numbers = NULL;
    int size = 0;

    if (argc == 2 && strcmp(argv[1], "--bench") == 0) {
        run_benchmark();
        return 0;
    }

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        if (!read_numbers(argv[2], &numbers, &size)) {
            printf("Не удалось прочитать файл %s\n", argv[2]);
            return 1;
        }

        char sorted_filename[512];
        snprintf(sorted_filename, sizeof(sorted_filename), "%s.sorted", argv[2]);

        process_numbers(numbers, size, sorted_filename);
        free(numbers);
        return 0;
    }

    if (argc != 1) {
        printf("Использование:\n");
        printf("  ./lab                 - ввод чисел с клавиатуры\n");
        printf("  ./lab --file имя      - чтение чисел из файла\n");
        printf("  ./lab --bench         - сравнение сортировок\n");
        return 1;
    }

    if (!read_from_keyboard(&numbers, &size))
        return 1;

    if (!write_numbers(INPUT_FILE, numbers, size)) {
        printf("Не удалось записать исходные числа в %s\n", INPUT_FILE);
        free(numbers);
        return 1;
    }

    printf("Исходный ряд записан в файл %s\n", INPUT_FILE);
    process_numbers(numbers, size, SORTED_FILE);

    free(numbers);
    return 0;
}
