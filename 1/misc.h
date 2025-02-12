#ifndef MISC_H
#define MISC_H
#include <stdlib.h>
typedef enum status { OK = 0, ERR = 1 } status;
typedef struct Line {
  size_t n;
  int *arr;
} Line;

typedef struct Matrix {
  size_t lines;
  Line *matr;
} Matrix;
#endif
