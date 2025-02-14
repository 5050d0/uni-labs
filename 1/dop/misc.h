#ifndef MISC_H
#define MISC_H
#include <stdio.h>
#include <stdlib.h>
typedef enum status { OK = 0, ERR = 1 } status;
typedef struct Line {
  size_t n;
  off_t offset;
} Line;

typedef struct Matrix {
  char *filename;
  size_t lines;
  FILE *file;
} Matrix;
#endif
