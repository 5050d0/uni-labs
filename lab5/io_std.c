
#include "defines.h"
#include "misc.h"
#include <stdio.h>
#include <stdlib.h>

#include <readline/readline.h>

int read_int_limited(int *, int, int);
int read_int(int *);

int read_int(int *n) {
  int code;
  int status = -1;
  while (((status != 0) & (status != 3))) {
    code = scanf("%d", n);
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
int read_int_limited(int *n, int lowerlimit, int upperlimit) {
  int code;
  int status = -1;
  while (((status != 0) & (status != 3))) {
    code = scanf("%d", n);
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
        printf("Надо ввести целое число не меньше %d и не больше %d!\n",
               lowerlimit, upperlimit);
      }
      break;
    default:
      printf("Надо ввести целое число не меньше %d и не больше %d!\n",
             lowerlimit, upperlimit);
      scanf("%*[^\n]");
      break;
    }
  }
  return status;
}
status print_array(record *array, int len) {
  printf("N\tword\tmeaning\tstress\n");
  for (int i = 0; i < len; i++) {
    printf("%d\t%s\t%s\t%d\n", i, array[i].word, array[i].meaning,
           array[i].stress);
  }
  return STATUS_OK;
}
status scan_array(record **ptr, int *len) {
  int n;
  printf("Enter the number of elements:");
  if (read_int_limited(&n, 0, 999999999) != 0)
    return STATUS_ERR;
  record *array = malloc(sizeof(record) * n);
  *len = n;
  for (int i = 0; i < n; i++) {
    record temp;
    char *word = NULL;
    char *meaning = NULL;
    int stress = -1;
    int flag = 0;
    do {
      word = readline("Enter the word:");
      if (word == NULL)
        flag = 1;
      else {
        if (check_word(word)) {
          printf("Word must be shorter than 20 letters");
          free(word);
          flag = 1;
        } else {
          flag = 0;
        }
      }
    } while (flag);
    flag = 0;
    do {
      meaning = readline("Enter the meaning:");
      if (meaning == NULL)
        flag = 1;
      else {
        if (check_word(meaning)) {
          printf("Meaning format!");
          free(word);
          flag = 1;
        } else {
          flag = 0;
        }
      }
    } while (flag);

    printf("Enter the number of the stressed letter:");
    if (read_int_limited(&stress, 1, strlen(word)) != 0)
      return STATUS_ERR;
    temp.stress = stress;
    temp.meaning = meaning;
    temp.word = word;
    array[i] = temp;
  }
  *ptr = array;
  return STATUS_OK;
}
