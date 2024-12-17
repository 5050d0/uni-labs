#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void swap(void *a, void *b, void *temp, size_t size) {
  memcpy(temp, a, size);
  memcpy(a, b, size);
  memcpy(b, temp, size);
}
char more(void *a, void *b, int (*compar)(void *, void *)) {
  return (compar)(a, b) > 0;
}
void bubblesort(void *ptr, size_t len, size_t size,

                int (*compar)(void *, void *)) {
  char *base = (char *)ptr;
  void *temp = malloc(size);
  for (size_t i = 0; i < len; i++) {
    char swp = 0;
    for (size_t j = 0; j < len - i - 1; j++) {
      char *a = base + j * size;
      char *b = base + (j + 1) * size;
      if (more(a, b, compar)) {
        swp = 1;
        swap(a, b, temp, size);
      }
    }
    if (!swp)
      break;
  }
  free(temp);
}
void heapify(char *base, size_t len, size_t i, size_t size,
             int (*compar)(void *, void *), void *temp) {

  size_t largest = i;
  size_t l = 2 * i + 1;
  size_t r = 2 * i + 2;

  if (l < len && more(base + l * size, base + largest * size, compar))
    largest = l;
  if (r < len && more(base + r * size, base + largest * size, compar))
    largest = r;

  if (largest != i) {
    swap(base + i * size, base + largest * size, temp, size);
    heapify(base, len, largest, size, compar, temp);
  }
}
void heapsort(void *ptr, size_t len, size_t size,
              int (*compar)(void *, void *)) {
  char *base = (char *)ptr;
  char *temp = malloc(size);
  for (size_t i = len / 2 - 1; i != SIZE_MAX; i--)
    heapify(base, len, i, size, compar, temp);

  for (size_t i = len - 1; i != SIZE_MAX; i--) {
    swap(base, base + size * i, temp, size);
    heapify(base, i, 0, size, compar, temp);
  }
  free(temp);
}
