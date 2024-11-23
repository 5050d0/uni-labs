#define wf wcsnlen
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#ifdef my_funcs
#include "mywchar.h"
#endif

#include "readwline.h"

#define DELIM L"\t "

typedef enum { OK = 0, ERR_MEM = 1, ERR_USR = 2 } code;

code ok(code);
wchar_t *process(const wchar_t *);

int main() {
  setlocale(LC_ALL, "");

#ifdef my_funcs
  wprintf(L"Собственная реализация функций\n");
#endif
#ifdef debug
  wprintf(L"Debug\n");
#endif

  wchar_t *line = readwline(L"Введите строку:");
  wchar_t *result;
  wf(line, 100);
  while (line != NULL) {
    result = process(line);
    if (result == NULL) {
      ok(ERR_MEM);
      return 1;
    }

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

wchar_t *process(const wchar_t *line) {

  if (wcslen(line) == 0) {
    return calloc(1, sizeof(wchar_t));
  }
#ifdef my_funcs
  size_t len = mywcslen(line);
#else
  size_t len = wcslen(line);
#endif

  wchar_t *state = NULL;
  wchar_t *result = malloc((len + 1) * sizeof(wchar_t));

#ifdef my_funcs
  wchar_t *newline = mywcsdup(line);
#else
  wchar_t *newline = wcsdup(line);
#endif

  if (newline == NULL || result == NULL)
    return NULL;

  int left = 0;
  int wordlen;
  int right = len - 1;
  wchar_t *word;
#ifdef my_funcs
  word = mywcstok(newline, DELIM, &state);
#else
  word = wcstok(newline, DELIM, &state);
#endif

  while (word != NULL) {
#ifdef my_funcs
    wordlen = mywcslen(word);
#else
    wordlen = wcslen(word);
#endif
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

#ifdef my_funcs
    word = mywcstok(NULL, DELIM, &state);
#else
    word = wcstok(NULL, DELIM, &state);
#endif
  }
  if (left > 0) {
    result[left - 1] = L'\0';
    result = realloc(result, left * sizeof(wchar_t));
  } else {
    result = realloc(result, sizeof(wchar_t));
    result[0] = L'\0';
  }

  free(newline);
  return result;
}
