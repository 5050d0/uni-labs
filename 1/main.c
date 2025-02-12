#include "input.h"
#include "irrmat.h"
#include "misc.h"
#include <stdio.h>
#include <stdlib.h>

void err();
status task(int *, Matrix *);
void task_print(int *, size_t);

int main() {
  Matrix mat = {0, NULL};
  int *answer = NULL;
  if (matrix_input(&mat) != OK) {
    err();
    goto END;
  }
  printf("Матрица:\n");
  matrix_print(&mat);

  answer = malloc(sizeof(int) * mat.lines);
  if (answer == NULL) {
    err();
    goto END;
  }
  if (task(answer, &mat) != OK) {
    err();
    goto END;
  }
  printf("Ответ:\n");
  task_print(answer, mat.lines);

END:
  free(answer);
  matrix_free(&mat);

  return 0;
}
void err() { printf("Прекращение работы!\n"); }

status task(int *arr, Matrix *mat) {
  for (size_t i = 0; i < mat->lines; i++) {
    size_t ind = 0;
    for (size_t j = 0; j < mat->matr[i].n; j++) {
      if (mat->matr[i].arr[j] < 0) {
        ind = mat->matr[i].n - 1;
        break;
      }
    }
    if (mat->matr[i].n) {
      arr[i] = mat->matr[i].arr[ind];
    }
  }

  return OK;
}
void task_print(int *arr, size_t len) {
  for (size_t i = 0; i < len; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}
