#include "input.h"
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Stack {
    size_t top;
    void** data;
    size_t N;
    size_t vals;
} Stack;

Stack* stack_new()
{
    size_t a = 0;
    printf("Введите длину вектора:");
    get_size_t(&a);

    Stack* stack = malloc(sizeof(Stack));
    if (stack == NULL)
        return stack;

    stack->data = calloc(sizeof(void*), a);
    stack->N = a;
    stack->top = 0;
    stack->vals = 0;
    return stack;
}
void stack_free(Stack* st, char freevals)
{
    if (st == NULL)
        return;
    if (st->data == NULL)
        return;
    if (freevals)
        for (size_t i = 0; i < st->N; i++)
            free(st->data[i]);

    free(st->data);
    free(st);
    return;
}

void* stack_pop(Stack* st)
{
    if (st->data != NULL) {
        if (st->vals == 0) {
            return NULL;
        } else {
            st->vals -= 1;
            if (st->top != 0) {
                st->top -= 1;
            } else {
                st->top = st->N - 1;
            }
            void* a = st->data[st->top];
            st->data[st->top] = NULL;
            return a;
        }
    } else {
        return NULL;
    }
}

void* stack_peek(Stack* st)
{
    if (st->data == NULL)
        return NULL;
    if (st->vals == 0)
        return NULL;
    if (st->top == 0)
        return st->data[st->N];
    else
        return st->data[st->top - 1];
}

status stack_push(Stack* st, void* val)
{
    if (st->data == NULL)
        return ERR;

    if (st->N == st->top) {
        st->top = 0;
    }
    free(st->data[st->top]);
    st->data[st->top] = val;
    st->top += 1;
    st->vals += 1;
    if (st->vals > st->N)
        st->vals = st->N;
    return OK;
}
