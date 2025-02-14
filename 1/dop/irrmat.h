#ifndef IRRMAT_H
#define IRRMAT_H
#include "misc.h"
#include <stdio.h>

status matrix_read(Matrix *mat);
status matrix_task(Matrix *mat, Matrix *ans);
void matrix_free(Matrix *mat);
void matrix_print(Matrix *mat);
#endif
