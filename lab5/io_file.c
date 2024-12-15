#include "defines.h"
#include "misc.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>

status scan_file_text(record **ptr, size_t *len, char *filename) {
  FILE *f = fopen(filename, "r");
  char *line = NULL;
  size_t i, t, counter;
  char skip;
  counter = 0;
  if (getline(&line, NULL, f) > 0) {
    *len = strtoul(line, NULL, 10);
  } else {
    printf("\nA %d\n", errno);
    return STATUS_ERR;
  }
  record *array = malloc(sizeof(record) * (*len));
  if (array == NULL) {
    printf("\nB\n");
    return STATUS_ERR;
  }
  while (getline(&line, NULL, f) > 0) {
    record currecord;
    i = 0;
    t = 0;
    while (line[i] != '\0') {
      if (line[i] == '\t')
        t += 1;
      i += 1;
    }
    if (t == 2) {
      char *word = strtok(line, "\t");
      currecord.word = strdup(word);
      if (!check_word(word))
        skip = 1;

      word = strtok(NULL, "\t");
      currecord.meaning = strdup(word);
      if (!check_meaning(word))
        skip = 1;

      word = strtok(NULL, "\t");
      currecord.stress = strtoimax(word, NULL, 10);
      if (!((currecord.stress < 1) | (currecord.stress > strlen(word) + 1))) {
        fprintf(stderr, "Skipping a line due to stress incorrect formmatting!");
        skip = 1;
      }

    } else
      skip = 1;

    if (!skip) {
      array[counter] = currecord;
      counter += 1;
    } else
      fprintf(stderr, "Skipping a line due to incorrect formatting!");

    free(line);
    line = NULL;
  }
  if (counter < *len) {
    array = realloc(array, sizeof(record) * counter);
    *len = counter;
    if (array == NULL) {
      printf("\nC\n");
      return STATUS_ERR;
    }
  }
  *ptr = array;
  fclose(f);

  return STATUS_OK;
}
status write_file_text(record *array, size_t len, char *filename) {

  FILE *f = fopen(filename, "w");
  fprintf(f, "%ld\n", len);
  for (size_t i = 0; i < len; i++) {
    fprintf(f, "%s\t%s\t%d\n", array[i].word, array[i].meaning,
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
    if ((wordlen > 21) || (word[wordlen] != '\0') ||
        (meaning[meaninglen] != '\0')) {
      fprintf(stderr, "Skipping one word due to incorrect data!");
      // Пропускаем
      i -= 1;
    } else {
      array[i] = currrecord;
    }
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
