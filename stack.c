#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void stack_init(Stack *stack) {
    stack->size = 0;
    stack->capacity = 10;
    stack->data = malloc(stack->capacity * sizeof(int));

    if (stack->data == NULL) {
        printf("Ошибка выделения памяти.\n");
        exit(1);
    }
}

void stack_push(Stack *stack, int value) {
    if (stack->size == stack->capacity) {
        stack->capacity *= 2;
        int *new_data = realloc(stack->data, stack->capacity * sizeof(int));

        if (new_data == NULL) {
            printf("Ошибка выделения памяти.\n");
            free(stack->data);
            exit(1);
        }

        stack->data = new_data;
    }

    stack->data[stack->size] = value;
    stack->size++;
}

void stack_free(Stack *stack) {
    free(stack->data);
    stack->data = NULL;
    stack->size = 0;
    stack->capacity = 0;
}
