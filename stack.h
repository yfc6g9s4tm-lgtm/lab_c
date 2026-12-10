
#ifndef STACK_H 
#define STACK_H 

// Описываем один элемент односвязного списка
typedef struct Node {
    int data;          // Число, которое хранится в элементе
    struct Node *next; // Указатель на следующий элемент списка
} Node;

// Описываем структуру стека
typedef struct {
    Node *top; // Указатель на верхний элемент стека
    int size;  // Количество элементов в стеке
} Stack;

// Объявляем функцию создания пустого стека
void stack_init(Stack *stack);

// Объявляем функцию добавления числа в стек
void stack_push(Stack *stack, int value);

// Объявляем функцию извлечения числа из стека
int stack_pop(Stack *stack, int *value);

// Объявляем функцию освобождения памяти стека
void stack_free(Stack *stack);

#endif // Завершаем защиту от повторного подключения
