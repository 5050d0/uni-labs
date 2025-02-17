#include "irrmat.h"
#include "input.h"
#include "misc.h"
#include <stdio.h>
#include <stdlib.h>

status matrix_input(Matrix *mat) {

  char cont = 0;
  while (cont != 1) {
    printf("Введите количество строк матрицы:");
    if (get_size_t(&mat->lines) != OK) {
      return ERR;
    }
    if (mat->lines > 0)
      cont = 1;
    else {
      printf("Количество строк в матрице больше нуля!\n");
    }
  }
  mat->matr = malloc(mat->lines * sizeof(Line));

  if (mat->matr == NULL)
    return ERR;
  Line line;
  for (size_t i = 0; i < mat->lines; i++) {

    printf("Введите количество элементов в %lu-ой строке матрицы:", i + 1);
    line.n = 0;
    while (line.n == 0) {
      if (get_size_t(&line.n) != OK) {
        return ERR;
      }
      if (line.n == 0) {
        printf("Число элементов в строке не может быть равно 0!\n");
      }
    }
    line.arr = malloc(sizeof(int) * line.n);
    if (line.arr == NULL)
      return ERR;
    for (size_t j = 0; j < line.n; j++) {
      printf("Введите %lu-ый элемент в %lu-ой строке матрицы:", j + 1, i + 1);
      if (get_int(&line.arr[j]) != OK) {
        return ERR;
      }
    }

    mat->matr[i] = line;
  }

  return OK;
}
void matrix_free(Matrix *mat) {
  if (mat->matr != NULL) {
    for (size_t i = 0; i < mat->lines; i++) {
      free(mat->matr[i].arr);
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
