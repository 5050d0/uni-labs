#include <stdio.h>
#include <stdlib.h>

#include "input.h"
#include "irrmat.h"
#include "misc.h"
#include <readline/readline.h>

void err();

int main() {

  char *srcname = readline("Введите имя файла с исходной матрицей:");
  char *destname =
      readline("Введите имя файла для записи результирующей матрицы:");
  Matrix mat = {srcname, 0, NULL};
  Matrix answer = {destname, 1, NULL};

  if (matrix_read(&mat) != OK) {
    err();
    goto END;
  }
  printf("Матрица:\n");
  matrix_print(&mat);

  if (matrix_task(&mat, &answer) != OK) {
    err();
    goto END;
  }
  printf("Ответ:\n");
  matrix_print(&answer);
END:
  matrix_free(&answer);
  matrix_free(&mat);

  return 0;
}
void err() { printf("Прекращение работы!\n"); }
