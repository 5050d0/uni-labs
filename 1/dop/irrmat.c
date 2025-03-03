#include "irrmat.h"
#include "misc.h"
#include <stdio.h>
#include <stdlib.h>

status matrix_read(Matrix *mat) {
  if (mat->file == NULL)
    mat->file = fopen(mat->filename, "r");
  if (mat->file == NULL) {
    printf("Ошибка открытия файла %s!", mat->filename);
    return ERR;
  }
  fseeko(mat->file, 0, SEEK_SET);
  if (fread(&mat->lines, sizeof(size_t), 1, mat->file) != 1) {
    printf("Ошибка работы с файлом %s!", mat->filename);
    return ERR;
  }
  mat->arr = malloc(sizeof(Line) * mat->lines);
  if (mat->arr == NULL) {
    printf("Ошибка памяти!\n");
    return ERR;
  }
  Line currline;

  for (size_t i = 0; i < mat->lines; i++) {
    if (fread(&currline.n, sizeof(size_t), 1, mat->file) != 1) {
      printf("Ошибка работы с файлом %s!", mat->filename);
      return ERR;
    }
    currline.offset = ftello(mat->file);

    mat->arr[i] = currline;
    fseeko(mat->file, currline.offset + sizeof(int) * currline.n, SEEK_SET);
  }

  return OK;
}
status matrix_task(Matrix *mat, Matrix *ans) {
  ans->file = fopen(ans->filename, "w+");
  if (ans->file == NULL) {
    printf("Ошибка работы с файлом %s!", ans->filename);
    return ERR;
  }

  if (mat->file == NULL)
    return ERR;
  size_t a = 1;
  if (fwrite(&a, sizeof(size_t), 1, ans->file) != 1) {
    printf("Ошибка работы с файлом %s!", ans->filename);
    return ERR;
  }
  if (fwrite(&mat->lines, sizeof(size_t), 1, ans->file) != 1) {
    printf("Ошибка работы с файлом %s!", ans->filename);
    return ERR;
  }
  int t;
  Line currline;
  char flag;
  for (size_t i = 0; i < mat->lines; i++) {
    currline = mat->arr[i];
    fseeko(mat->file, currline.offset, SEEK_SET);
    flag = 0;
    for (size_t j = 0; j < currline.n; j++) {
      if (fread(&t, sizeof(int), 1, mat->file) != 1) {
        return ERR;
      }
      if (t <= 0) {
        flag = 1;
      }
    }
    if (flag == 1) {
      fseeko(mat->file, currline.offset + sizeof(int) * (currline.n - 1),
             SEEK_SET);

      // t
    } else {
      fseeko(mat->file, currline.offset, SEEK_SET);
      // first
    }
    if (fread(&t, sizeof(int), 1, mat->file) != 1) {
      return ERR;
    }

    if (fwrite(&t, sizeof(int), 1, ans->file) != 1) {
      printf("Ошибка работы с файлом %s!", ans->filename);
      return ERR;
    }
  }
  return OK;
}

void matrix_free(Matrix *mat) {
  if (mat->file != NULL)
    fclose(mat->file);
  free(mat->filename);
  if (mat->arr != NULL)
    free(mat->arr);
}
status matrix_print(Matrix *mat) {
  if (mat->file == NULL)
    return OK;
  printf("Lines:%lu\n", mat->lines);
  int t;
  Line currline;
  for (size_t i = 0; i < mat->lines; i++) {
    currline = mat->arr[i];

    fseeko(mat->file, currline.offset, SEEK_SET);
    for (size_t j = 0; j < currline.n; j++) {
      if (fread(&t, sizeof(int), 1, mat->file) != 1) {
        printf("Ошибка работы с файлом %s!", mat->filename);
        return ERR;
      }
      printf("%d\t", t);
    }
    printf("\n");
  }
  return OK;
}
