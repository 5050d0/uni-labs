#include "input.h"
#include "irrmat.h"
#include "misc.h"
#include <stdio.h>
#include <stdlib.h>

void err();
status task(Line *, Matrix *);
status end(status, Line *, Matrix *);

int main() {
  Matrix mat = {0, NULL};
  Line answer = {0, NULL};
  if (matrix_input(&mat) != OK) {
    return (end(ERR, &answer, &mat));
  }
  printf("Матрица:\n");
  matrix_print(&mat);

  answer.n = mat.lines;
  answer.arr = malloc(sizeof(int) * mat.lines);

  if (answer.arr == NULL) {
    return (end(ERR, &answer, &mat));
  }
  if (task(&answer, &mat) != OK) {
    return (end(ERR, &answer, &mat));
  }
  printf("Ответ:\n");
  line_print(&answer);

  return end(OK, &answer, &mat);
}
status end(status stat, Line *answer, Matrix *mat) {
  if (stat != OK) {
    err();
  }
  matrix_free(mat);
  line_free(answer);
  return stat;
}
void err() { printf("Ошибка!\nПрекращение работы!\n"); }

status task(Line *ans, Matrix *mat) {
  for (size_t i = 0; i < mat->lines; i++) {
    size_t ind = 0;
    for (size_t j = 0; j < mat->matr[i].n; j++) {
      if (mat->matr[i].arr[j] <= 0) {
        ind = mat->matr[i].n - 1;
        break;
      }
    }
    if (mat->matr[i].n) {
      ans->arr[i] = mat->matr[i].arr[ind];
    }
  }

  return OK;
}
