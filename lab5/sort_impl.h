
#ifndef SORT_IMPL_H
#define SORT_IMPL_H
#include <stdlib.h>

void bubblesort(void *base, size_t len, size_t size,
                int (*compar)(void *, void *));
void heapsort(void *base, size_t len, size_t size,
                int (*compar)(void *, void *));

#endif

