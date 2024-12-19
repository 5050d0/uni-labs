
#include "defines.h"
#include "misc.h"
#include "myreadline.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_zu_limited(size_t *, size_t, size_t);
int read_zu(size_t *);

int read_zu(size_t *n) {
  int code;
  int status = -1;
  while (((status != 0) & (status != 3))) {
    code = scanf("%zu", n);
    if (getchar() != '\n' && code != EOF)
      code = 0;
    switch (code) {
    case EOF:
      status = 3;
      break;
    case 1:
      status = 0;
      break;
    default:
      printf("Надо ввести целое число!\n");
      scanf("%*[^\n]");
      break;
    }
  }
  return status;
}
int read_zu_limited(size_t *n, size_t lowerlimit, size_t upperlimit) {
  int code;
  int status = -1;
  while (((status != 0) & (status != 3))) {
    code = scanf("%zu", n);
    if (getchar() != '\n' && code != EOF)
      code = 0;
    switch (code) {
    case EOF:
      status = 3;
      break;
    case 1:
      if ((*n >= lowerlimit) && (*n <= upperlimit)) {
        status = 0;
      } else {
        printf("Надо ввести целое число не меньше %zu и не больше %zu!\n",
               lowerlimit, upperlimit);
      }
      break;
    default:
      printf("Надо ввести целое число не меньше %zu и не больше %zu!\n",
             lowerlimit, upperlimit);
      scanf("%*[^\n]");
      break;
    }
  }
  return status;
}
status print_array(record *array, size_t len) {
  printf("N\tword\tmeaning\tstress\n");
  for (size_t i = 0; i < len; i++) {
    printf("%zu\t%s\t%s\t%zu\n", i, array[i].word, array[i].meaning,
           array[i].stress);
  }
  return STATUS_OK;
}
status scan_array(record **ptr, size_t *len) {
  size_t n;
  printf("Enter the number of elements:");
  if (read_zu_limited(&n, 0, 999999999) != 0)
    return STATUS_ERR;
  record *array = malloc(sizeof(record) * n);
  *len = n;
  for (int i = 0; i < n; i++) {
    record temp;
    char *word = NULL;
    char *meaning = NULL;
    size_t stress = -1;
    int flag = 0;
    do {
      word = myreadline(stdin, "Enter the word:");
      if (word == NULL)
        flag = 1;
      else {
        if (check_word(word)) {
          printf("Word must be from 1 to 20 letters and can't contain tabs!\n");
          free(word);
          flag = 1;
        } else {
          flag = 0;
        }
      }
    } while (flag);
    flag = 0;
    do {
      meaning = myreadline(stdin, "Enter the meaning:");
      if (meaning == NULL)
        flag = 1;
      else {
        if (check_meaning(meaning)) {
          printf("Meaning can't contain tabs!\n");
          free(meaning);
          flag = 1;
        } else {
          flag = 0;
        }
      }
    } while (flag);

    printf("Enter the number of the stressed letter:");
    if (read_zu_limited(&stress, 1, strlen(word)) != 0)
      return STATUS_ERR;
    temp.stress = stress;
    temp.meaning = meaning;
    temp.word = word;
    array[i] = temp;
  }
  *ptr = array;
  return STATUS_OK;
}
