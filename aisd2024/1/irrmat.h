#ifndef IRRMAT_H
#define IRRMAT_H
#include "misc.h"
#include <stdio.h>

typedef struct Line {
  size_t n;
  int *arr;
} Line;

typedef struct Matrix {
  size_t lines;
  Line *matr;
} Matrix;
status matrix_input(Matrix *mat);
void matrix_free(Matrix *mat);
void matrix_print(Matrix *mat);
void line_free(Line *line);
void line_print(Line *line);
#endif
