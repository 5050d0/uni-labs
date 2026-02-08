#include <stdio.h>
#include <stdlib.h>

#include "irrmat.h"
#include "misc.h"
#include <readline/readline.h>

void err();
status end(status stat, Matrix *answer, Matrix *mat);

int main() {

  char *srcname = readline("Введите имя файла с исходной матрицей:");
  char *destname =
      readline("Введите имя файла для записи результирующей матрицы:");
  if ((srcname == NULL) || (destname == NULL) || (strlen(srcname) <= 0) ||
      (strlen(destname) <= 0)) {
    return 1;
  }
  Matrix mat = {srcname, 0, NULL, NULL};
  Matrix answer = {destname, 1, NULL, NULL};

  if (matrix_read(&mat) != OK) {
    return end(ERR, &answer, &mat);
  }
  printf("Матрица:\n");
  matrix_print(&mat);

  if (matrix_task(&mat, &answer) != OK) {
    return end(ERR, &answer, &mat);
  }
  if (matrix_read(&answer) != OK) {
    return end(ERR, &answer, &mat);
  }
  printf("Ответ:\n");
  matrix_print(&answer);
  return end(OK, &answer, &mat);
}
status end(status stat, Matrix *answer, Matrix *mat) {
  if (stat != OK) {
    err();
  }
  matrix_free(mat);
  matrix_free(answer);
  return stat;
}
void err() { printf("Прекращение работы!\n"); }
