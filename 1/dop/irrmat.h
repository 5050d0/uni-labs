#ifndef IRRMAT_H
#define IRRMAT_H
#include "misc.h"
#include <stdio.h>
typedef struct Line {
  size_t n;
  off_t offset;
} Line;

typedef struct Matrix {
  char *filename;
  size_t lines;
  FILE *file;
  Line* arr;
} Matrix;

status matrix_read(Matrix *mat);
status matrix_task(Matrix *mat, Matrix *ans);
void matrix_free(Matrix *mat);
status matrix_print(Matrix *mat);
#endif
