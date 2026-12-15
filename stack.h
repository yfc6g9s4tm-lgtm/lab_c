#ifndef STACK_H
#define STACK_H

typedef struct {
    int *data;
    int size;
    int capacity;
} Stack;

void stack_init(Stack *stack);
void stack_push(Stack *stack, int value);
void stack_free(Stack *stack);

#endif
