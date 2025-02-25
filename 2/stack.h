#ifndef STACK_H
#define STACK_H

typedef enum status { OK = 0, ERR = 1, ERR_OOM = 2 } status;

typedef struct Stack Stack;

Stack *stack_new();
void stack_free(Stack *);

void *stack_pop(Stack *);
void *stack_peek(Stack *);
status stack_push(Stack *, void *);

#endif
