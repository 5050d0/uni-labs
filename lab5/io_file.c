#include "defines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>

status scan_file_text(record **ptr, int *size_t, char *filename) {
  FILE *f = fopen(filename, "r");
  fclose(f);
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
status scan_file_bin(record **p, size_t *len, char *filename) {
  FILE *f = fopen(filename, "r");
  size_t n;
  if (fread(&n, sizeof(size_t), 1, f) != 1)
    return STATUS_ERR;

  record *array = malloc(sizeof(record) * n);
  if (array == NULL)
    return STATUS_ERR;

  for (size_t i = 0; i < n; i++) {
    record currrecord;

    size_t *sizes = malloc(sizeof(size_t) * 3);
    if (sizes == NULL)
      return STATUS_ERR;

    if (fread(sizes, sizeof(size_t), 3, f) != 3)
      return STATUS_ERR;
    currrecord.stress = sizes[0];

    size_t wordlen = sizes[1];
    size_t meaninglen = sizes[2];
    free(sizes);

    char *word = malloc(wordlen * sizeof(char));
    char *meaning = malloc(meaninglen * sizeof(char));
    if ((word == NULL) || (meaning == NULL))
      return STATUS_ERR;
    if (fread(word, sizeof(char), wordlen, f) != wordlen)
      return STATUS_ERR;
    if (fread(meaning, sizeof(char), meaninglen, f) != meaninglen)
      return STATUS_ERR;
    // todo: valid
    currrecord.meaning = meaning;
    currrecord.word = word;

    array[i] = currrecord;
  }
  *p = array;
  *len = n;
  fclose(f);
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
