#include "defines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

status scan_file_text(record **ptr, int *size_t, char *filename) {
  FILE *f = fopen(filename, "r");
}
status write_file_text(record *array, size_t len, char *filename) {

  FILE *f = fopen(filename, "w");
  for (size_t i = 0; i < len; i++) {
    fprintf(f, "%ld\t%s\t%s\t%d\n", i, array[i].word, array[i].meaning,
            array[i].stress);
  }
  fclose(f);
  return STATUS_OK;
}
status scan_file_bin(record **ptr, size_t *len, char *filename) {
  size_t mem = 0;
  size_t count_buf = 1;
  FILE *f = fopen(filename, "r");
  size_t n;
  if (fread(&n, sizeof(size_t), 1, f) != 1)
    return STATUS_ERR;

  *ptr = malloc(sizeof(record) * n);
  if (*ptr == NULL)
    return STATUS_ERR;

  for (size_t i = 0; i < n; i++) {
    record *currecord = ptr[i];
    size_t t;
    if (fread(&t, sizeof(size_t), 1, f) != sizeof(size_t))
      return STATUS_ERR;

    if (t - sizeof(size_t) * 2 > count_buf * BUFSIZ - mem) {
      count_buf += 1;
      *ptr = realloc(*ptr, count_buf * BUFSIZ);
      if (*ptr == NULL)
        return STATUS_ERR;
    }
    mem -= t - sizeof(size_t) * 2;

    size_t *sizes = malloc(sizeof(size_t) * 3);
    if (sizes == NULL)
      return STATUS_ERR;

    if (fread(&sizes, sizeof(size_t), 3, f) != 3)
      return STATUS_ERR;
    record *currrecord = ptr[i];
    currrecord->stress = sizes[0];

    size_t wordlen = sizes[1];
    size_t meaninglen = sizes[2];
    free(sizes);
  }

  return STATUS_OK;
}
status write_file_bin(record *array, size_t len, char *filename) {
  FILE *f = fopen(filename, "w");

  fwrite(&len, sizeof(size_t), 1, f);
  for (int i = 0; i < len; i++) {
    size_t wordlen = strlen(array[i].word) + 1;
    size_t meaninglen = strlen(array[i].meaning) + 1;

    fwrite(&(array[i].stress), sizeof(size_t), 1, f);
    fwrite(&wordlen, sizeof(size_t), 1, f);
    fwrite(&meaninglen, sizeof(size_t), 1, f);

    fwrite(array[i].word, sizeof(char), strlen(array[i].word) + 1, f);
    fwrite(array[i].meaning, sizeof(char), strlen(array[i].meaning) + 1, f);
  }
  fclose(f);
  return STATUS_OK;
}
