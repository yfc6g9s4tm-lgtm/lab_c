
#include <stdio.h>      
#include <stdlib.h>     
#include <time.h>       

#include "benchmark.h"  
#include "stack.h"      
#include "sort.h"       
#include "fileio.h"     

// Запускаем проверку скорости двух алгоритмов сортировки
void run_benchmark(void) {

    // Создаём CSV-файл для сохранения результатов измерений
    FILE *csv = fopen("benchmark.csv", "w");

    // Проверяем, удалось ли открыть файл
    if (csv == NULL) {
        printf("Не удалось создать benchmark.csv\n");
        return;
    }

    // Записываем заголовки столбцов CSV-файла
    fprintf(csv, "size,insertion_seconds,merge_seconds\n");

    // Инициализируем генератор случайных чисел
    srand((unsigned int)time(NULL));

    // Выводим заголовок таблицы в терминал
    printf("\nРазмер | Вставки (сек.) | Слияние (сек.)\n");
    printf("-----------------------------------------\n");

    // Задаём размеры списков для тестирования
    
int sizes[] = {100, 500, 1000, 5000, 10000, 20000, 40000, 60000, 80000, 100000};


    // Вычисляем количество размеров в списке
    int count_sizes = sizeof(sizes) / sizeof(sizes[0]);

    // Последовательно проверяем каждый размер
    for (int s = 0; s < count_sizes; s++) {

        // Получаем текущий размер списка
        int n = sizes[s];

        // Создаём три стека для одного теста
        Stack original;
        Stack a;
        Stack b;

        // Инициализируем все стеки
        stack_init(&original);
        stack_init(&a);
        stack_init(&b);

        // Создаём переменную для имени тестового файла
        char filename[64];

        // Формируем имя файла с размером теста
        snprintf(filename, sizeof(filename), "test_%d.txt", n);

        // Заполняем исходный стек случайными числами
        for (int i = 0; i < n; i++) {

            // Генерируем число от -100000 до 100000
            int value = rand() % 200001 - 100000;

            // Добавляем число в исходный стек
            stack_push(&original, value);
        }

        // Сохраняем исходные числа в тестовый файл
        if (!write_numbers(filename, &original)) {

            // Сообщаем об ошибке записи
            printf("Ошибка записи файла %s\n", filename);

            // Освобождаем выделенную память
            stack_free(&original);
            stack_free(&a);
            stack_free(&b);

            // Закрываем CSV-файл
            fclose(csv);

            // Завершаем бенчмарк
            return;
        }

        // Получаем указатель на первый узел исходного стека
        Node *current = original.top;

        // Создаём две одинаковые копии исходных данных
        while (current != NULL) {

            // Копируем значение для сортировки вставками
            stack_push(&a, current->data);

            // Копируем значение для сортировки слиянием
            stack_push(&b, current->data);

            // Переходим к следующему узлу
            current = current->next;
        }

        // Создаём переменные для хранения времени
        double insertion_time = 0.0;
        double merge_time = 0.0;

        // Запоминаем время начала сортировки вставками
        clock_t start_insertion = clock();

        // Выполняем сортировку вставками
        insertion_sort(&a);

        // Запоминаем время окончания сортировки вставками
        clock_t finish_insertion = clock();

        // Переводим затраченное время в секунды
        insertion_time =
            (double)(finish_insertion - start_insertion)
            / CLOCKS_PER_SEC;

        // Запоминаем время начала сортировки слиянием
        clock_t start_merge = clock();

        // Выполняем сортировку слиянием
        merge_sort(&b);

        // Запоминаем время окончания сортировки слиянием
        clock_t finish_merge = clock();

        // Переводим затраченное время в секунды
        merge_time =
            (double)(finish_merge - start_merge)
            / CLOCKS_PER_SEC;

        // Записываем оба измеренных результата в CSV
        fprintf(csv, "%d,%.8f,%.8f\n",
                n, insertion_time, merge_time);

        // Сохраняем данные CSV после каждой строки
        fflush(csv);

        // Выводим результаты обеих сортировок
        printf("%6d | %13.6f | %13.6f\n",
               n, insertion_time, merge_time);

        // Освобождаем память исходного стека
        stack_free(&original);

        // Освобождаем память стека после сортировки вставками
        stack_free(&a);

        // Освобождаем память стека после сортировки слиянием
        stack_free(&b);
    }

    // Закрываем CSV-файл
    fclose(csv);

    // Сообщаем об окончании тестирования
    printf("\nВсе тесты завершены!\n");

    // Показываем имя файла с результатами
    printf("Результаты записаны в benchmark.csv\n");

    // Сообщаем о создании тестовых файлов
    printf("Созданы файлы test_*.txt\n");
}
