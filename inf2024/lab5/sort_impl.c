#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void swap(void *a, void *b, size_t size) {
  void *temp = malloc(size);
  memcpy(temp, a, size);
  memcpy(a, b, size);
  memcpy(b, temp, size);
  free(temp);
}
char more(void *a, void *b, int (*compar)(const void *, const void *)) {
  return (compar)(a, b) > 0;
}
void bubblesort(void *ptr, size_t len, size_t size,

                int (*compar)(const void *, const void *)) {
  char *base = (char *)ptr;
  for (size_t i = 0; i < len; i++) {
    char swp = 0;
    for (size_t j = 0; j < len - i - 1; j++) {
      char *a = base + j * size;
      char *b = base + (j + 1) * size;
      if (more(a, b, compar)) {
        swp = 1;
        swap(a, b, size);
      }
    }
    if (!swp)
      break;
  }
}
void heapify(char *base, size_t len, size_t i, size_t size,
             int (*compar)(const void *, const void *)) {

  size_t largest = i;
  size_t l = 2 * i + 1;
  size_t r = 2 * i + 2;

  if (l < len && more(base + l * size, base + largest * size, compar))
    largest = l;
  if (r < len && more(base + r * size, base + largest * size, compar))
    largest = r;

  if (largest != i) {
    swap(base + i * size, base + largest * size, size);
    heapify(base, len, largest, size, compar);
  }
}
void heapsort(void *ptr, size_t len, size_t size,
              int (*compar)(const void *, const void *)) {
  char *base = (char *)ptr;
  for (size_t i = len / 2 - 1; i != SIZE_MAX; i--)
    heapify(base, len, i, size, compar);

  for (size_t i = len - 1; i != SIZE_MAX; i--) {
    swap(base, base + size * i, size);
    heapify(base, i, 0, size, compar);
  }
}
