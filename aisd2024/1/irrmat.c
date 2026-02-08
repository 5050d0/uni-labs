#include "input.h"
#include "irrmat.h"
#include "misc.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

status matrix_input(Matrix *mat) {

  size_t targetlines = 0;
  printf("Введите количество строк матрицы:");
  if (get_size_t_limited(&targetlines, 1, ULONG_MAX) != OK) { //
    return ERR;
  }
  mat->matr = malloc(targetlines * sizeof(Line));

  if (mat->matr == NULL)
    return ERR;
  Line line;
  for (size_t i = 0; i < targetlines; i++) {

    printf("Введите количество элементов в %lu-ой строке матрицы:", i + 1);
    line.n = 0;
    if (get_size_t_limited(&line.n, 1, ULONG_MAX) != OK) {
      return ERR;
    }
    line.arr = malloc(sizeof(int) * line.n);
    if (line.arr == NULL)
      return ERR;
    for (size_t j = 0; j < line.n; j++) {
      printf("Введите %lu-ый элемент в %lu-ой строке матрицы:", j + 1, i + 1);
      if (get_int(&line.arr[j]) != OK) {
        free(line.arr);
        return ERR;
      }
    }

    mat->matr[i] = line;
    mat->lines = i + 1;
  }

  return OK;
}
void matrix_free(Matrix *mat) {
  if (mat->matr != NULL) {
    for (size_t i = 0; i < mat->lines; i++) {
      line_free(&mat->matr[i]);
    }
    free(mat->matr);
  }
}
void line_print(Line *line) {
  for (size_t j = 0; j < line->n; j++) {
    printf("%d\t", line->arr[j]);
  }
  printf("\n");
}
void line_free(Line *line) { free(line->arr); }
void matrix_print(Matrix *mat) {
  for (size_t i = 0; i < mat->lines; i++) {
    line_print(&mat->matr[i]);
  }
}
