#include "queue.h"
#include <stdlib.h>

char queue_get(queue* queue, size_t* ptr)
{
    if (!queue || !queue->head)
        return 1;
    if (ptr)
        *ptr = queue->head->val;
    if (queue->head == queue->tail) {
        free(queue->head);
        queue->head = NULL;
        queue->tail = NULL;
    } else {
        qnode* t = queue->head;
        queue->head = queue->head->next;
        free(t);
    }
    return 0;
}
char queue_peek(queue* queue, size_t* ptr)
{
    if (!queue || !queue->head)
        return 1;
    if (ptr)
        *ptr = queue->head->val;
    return 0;
}
char queue_insert(queue* queue, size_t val)
{
    if (!queue)
        return 1;
    qnode* node = calloc(1, sizeof(qnode));
    if (!node)
        return 1;
    node->val = val;
    if (queue->tail) {
        queue->tail->next = node;
    }
    queue->tail = node;
    if (!queue->head)
        queue->head = node;
    return 0;
}
queue* queue_new()
{
    return calloc(1, sizeof(queue));
}
void queue_free(queue* queue)
{
    while (queue_get(queue, NULL) == 0)
        ;
    free(queue);
}
