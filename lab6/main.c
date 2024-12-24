#include "defines.h"
#include "liststring.h"
#include <stdio.h>
#include <stdlib.h>

code process(string *);
int main() {
  code c = CODE_OK;
  char stop = 0;
  string str;
  while ((c != CODE_ERR) && (c != CODE_STOP) && (!stop)) {
    str.head = NULL;
    printf("Введите строку:     ");
    if ((c = string_input(&str)) != CODE_OK) {
      if (c != CODE_STOP)
        continue;
      stop = 1;
    }
    printf("Исходная строка:   ");
    string_print(&str);
    if ((c = process(&str)) != CODE_OK)
      continue;
    printf("Полученная строка: ");
    string_print(&str);

    string_free(&str);
  }
  if (stop == 1) {
    printf("Прекращение работы...\n");
  } else if (c == CODE_ERR) {
    printf("Ошибка! Прекращение работы...\n");
  }
}

int ptrcmp(const void *a, const void *b) {
  return string_cmp(*(string **)a, *(string **)b);
}
code process(string *str) {
  size_t len = string_len(str);

  string **array = calloc(len, sizeof(string *));
  string *word = NULL;
  node *current = NULL;

  word = string_sep(str, ' ', &current);
  size_t arrlen = 0;
  while (word != NULL) {
    array[arrlen] = word;
    arrlen++;
    word = string_sep(NULL, ' ', &current);
  }

  qsort(array, arrlen, sizeof(string *), ptrcmp);

  str->head = NULL;
  for (size_t i = 0; i < arrlen; i++) {

    string_add(str, array[i]);
    if (i != arrlen - 1) {
      string_append(str, ' ');
    }
    free(array[i]);
  }

  free(array);

  return CODE_OK;
}
