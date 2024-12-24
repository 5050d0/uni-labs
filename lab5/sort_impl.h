
#ifndef SORT_IMPL_H
#define SORT_IMPL_H
#include <stdlib.h>

void bubblesort(void *base, size_t len, size_t size,
                int (*)(const void *, const void *));

void heapsort(void *base, size_t len, size_t size,
                int (*)(const void *, const void *));

#endif

