#pragma once

#include <stdlib.h>
typedef struct qnode {
    size_t val;
    struct qnode* next;
} qnode;

typedef struct queue {
    qnode* head;
    qnode* tail;
} queue;

queue* queue_new();
void queue_free(queue*);
char queue_get(queue* queue, size_t*);
char queue_peek(queue* queue, size_t*);
char queue_insert(queue* queue, size_t val);
