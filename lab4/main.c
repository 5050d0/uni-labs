#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#include "readwline.h"

#define DELIM L"\t "

typedef enum { OK = 0, ERR_MEM = 1, ERR_USR = 2 } code;

code ok(code);
code process(const wchar_t *, wchar_t **);

int main() {
  setlocale(LC_ALL, "");

  wchar_t *line = readwline(L"Введите строку:");
  wchar_t *result;

  while (line != NULL) {
    result = malloc((wcslen(line) + 1) * sizeof(wchar_t));
    if (result == NULL) {
      ok(ERR_MEM);
      return 1;
    }
    if (ok(process(line, &result)) != OK)
      return 1;

    wprintf(L"Результат:    \"%ls\"\n", result);
    free(result); // result = NULL;
    free(line);   // line = NULL;

    line = readwline(L"Введите строку:");
  }
  wprintf(L"\n");
  return 0;
}

code ok(code n) {
  switch (n) {
  case OK:
    break;
  case ERR_MEM:
    wprintf(L"Ошибка памяти!");
    break;
  case ERR_USR:
    wprintf(L"Ошибка!");
    break;
  }
  return n;
}

code process(const wchar_t *line, wchar_t **r) {

  if (wcslen(line) == 0) {
    *r = realloc(*r, sizeof(wchar_t));
    if (*r == NULL)
      return ERR_MEM;
    *r[0] = L'\0';
    return OK;
  }

  wchar_t *state;
  wchar_t *result = *r;
  wchar_t *newline = wcsdup(line);
  if (newline == NULL)
    return ERR_MEM;

  int left = 0;
  int wordlen;
  int right = wcslen(newline) - 1;

  wchar_t *word = wcstok(newline, DELIM, &state);
  while (word != NULL) {
    wordlen = wcslen(word);

    for (int k = 0; k < wordlen; k++) {
      while ((line[right] == L' ') | (line[right] == L'\t')) {
        right -= 1;
      }
      result[left] = line[right];
      left += 1;
      right -= 1;
    }

    result[left] = L' ';
    left += 1;
    word = wcstok(NULL, DELIM, &state);
  }
  if (left > 0) {
    result[left - 1] = L'\0';
    result = realloc(result, left * sizeof(wchar_t));
  }

  else {
    result = realloc(result, sizeof(wchar_t));
    result[0] = L'\0';
  }

  if (result == NULL)
    return ERR_MEM;
  free(newline);
  *r = result;

  return OK;
}
