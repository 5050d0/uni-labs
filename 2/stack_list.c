#include "stack.h"
#include <stdlib.h>
typedef struct Node {
  void *data;
  struct Node *next;
} Node;

typedef struct Stack {
  Node *head;
};

Stack *stack_new() { return calloc(sizeof(Stack), 1); }
void stack_free(Stack *st) {
  if (st == NULL) {
    return;
  }
  if (st->head == NULL) {
    free(st);
    return;
  }
  Node *b;
  for (Node *curr = st->head; curr->next != NULL; curr = b) {
    b = curr->next;
    free(curr);
  }
  free(b);
  free(st);
}

void *stack_pop(Stack *st) {
  if (st->head != NULL) {
    Node *a = st->head;
    st->head = st->head->next;
    void *b = a->data;
    free(a);
    return b;

  } else {
    return NULL;
  }
}
void *stack_peek(Stack *st) {
  if (st->head != NULL) {
    return st->head->data;
  } else {
    return NULL;
  }
}
status stack_push(Stack *st, void *val) {
  Node *a = malloc(sizeof(Node));
  if (a == NULL)
    return ERR;

  a->data = val;
  a->next = st->head;
  st->head = a;
  return OK;
}
