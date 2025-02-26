#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

#define STACK_LEN 1000

typedef struct Stack {
  size_t top;
  void **data;
  size_t N;
} Stack;

Stack *stack_new() {
  Stack *stack = malloc(sizeof(Stack));
  stack->data = malloc(sizeof(void *) * STACK_LEN);
  stack->N = STACK_LEN;
  stack->top = 0;
  return stack;
}
void stack_free(Stack *st, char freevals, void (*func)(void *)) {
  if (st == NULL)
    return;
  if (st->data == NULL)
    return;
  for (size_t i = 0; i < st->top; i++) {
    free(st->data[i]);
  }
  free(st->data);
  free(st);
  return;
}

void *stack_pop(Stack *st) {
  if (st->data != NULL) {
    if (st->top == 0) {
      return NULL;
    } else {
      st->top -= 1;
      return st->data[st->top];
    }
  } else {
    return NULL;
  }
}
void *stack_peek(Stack *st) {
  if (st->data != NULL) {
    if (st->top == 0) {
      return NULL;
    } else {
      return st->data[st->top];
    }
  } else {
    return NULL;
  }
}
status stack_push(Stack *st, void *val) {
  if (st->data == NULL)
    return ERR;
  if (st->N == st->top)
    return ERR_OOM;
  st->data[st->top] = val;
  st->top += 1;
  return OK;
}
