
#ifndef SORT_H 
#define SORT_H 

#include "stack.h" // Подключаем описание стека и узлов списка

// Объявляем сортировку вставками для односвязного списка
void insertion_sort(Stack *stack);

// Объявляем сортировку слиянием для односвязного списка
void merge_sort(Stack *stack);

// Объявляем вспомогательную функцию сортировки вставками
Node *insert_node(Node *sorted, Node *node);

// Объявляем функцию разделения списка на две части
Node *split_list(Node *head);

// Объявляем функцию объединения двух отсортированных списков
Node *merge_lists(Node *left, Node *right);

// Объявляем рекурсивную функцию сортировки слиянием
Node *merge_sort_recursive(Node *head);

#endif // Завершаем защиту от повторного подключения

