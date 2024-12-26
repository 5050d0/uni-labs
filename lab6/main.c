#include "defines.h"
#include "liststring.h"
#include <stdio.h>
#include <stdlib.h>

code process(string *, char);
int main() {
  char *seps = " \t";
  code c = CODE_OK;
  char stop = 0;
  string str;
  while ((c != CODE_ERR) && (c != CODE_STOP) && (!stop)) {
    str.head = NULL;
    printf("Введите строку:");
    if ((c = string_input(&str)) != CODE_OK) {
      if (c != CODE_STOP)
        continue;
      stop = 1;
    }
    printf("Исходная строка:   ");
    string_print(&str);
    string_unspace(&str, seps);
    if ((c = process(&str, seps[0])) != CODE_OK)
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
  string astring = {*(node **)a};
  string bstring = {*(node **)b};
  return string_cmp(&astring, &bstring);
}
code process(string *str, char sep) {
  size_t len = string_len(str);

  node **array = calloc(len, sizeof(node *));
  node *word = NULL;

  node *current = NULL;
  word = string_sep(str, sep, &current);
  size_t arrlen = 0;
  while (word != NULL) {
    array[arrlen] = word;
    arrlen++;
    word = string_sep(NULL, sep, &current);
  }
  //
  qsort(array, arrlen, sizeof(node *), ptrcmp);
  str->head = NULL;
  current = NULL;
  node *prev = NULL;
  for (size_t i = 0; i < arrlen; i++) {
    if (str->head == NULL) {
      str->head = array[i];
    }
    if (array[i] != NULL) {
      if (current != NULL) {
        current->next = array[i];
      } else {
        current = array[i];
      }
      while (current->next != NULL) {
        prev = current;
        current = current->next;
      }
    }
  }
  if (prev != NULL) {
    if (current->data == sep) {
      free(current);
      prev->next = NULL;
    }
  }
  free(array);

  return CODE_OK;
}
