#ifndef STACK_H
#define STACK_H
#include "misc.h"

typedef struct Stack Stack;

Stack *stack_new();
void stack_free(Stack *,char freevals,void (*func)(void*));

void *stack_pop(Stack *);
void *stack_peek(Stack *);
status stack_push(Stack *, void *);

#endif
