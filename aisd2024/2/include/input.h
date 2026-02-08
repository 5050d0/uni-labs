#ifndef INPUT_H
#define INPUT_H
#include <stdio.h>
int get_int(int *a);
size_t get_size_t(size_t *a);

int get_int_limited(int *a, int min, int max);
size_t get_size_t_limited(size_t *a, size_t min, size_t max);
#endif
