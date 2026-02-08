#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#if my_funcs
#include "mywchar.h"
#endif

#include "funcdef.h"
#include "readwline.h"

#if speedtest
#include <time.h>
#endif

#define DELIM L"\t "

typedef enum { OK = 0, ERR_MEM = 1, ERR_USR = 2 } code;

code ok(code);
wchar_t *process(const wchar_t *);

int main() {
  setlocale(LC_ALL, "");

#if my_funcs
  wprintf(L"Собственная реализация функций\n");
#endif
#if debug
  wprintf(L"Debug\n");
#endif

#if speedtest
  wchar_t *line = readwline(L"");
#else
  wchar_t *line = readwline(L"Введите строку:");
#endif
  wchar_t *result;

  while (line != NULL) {
#if speedtest
    clock_t time = clock();
#endif
    result = process(line);
#if speedtest
    wprintf(L"%lf\n", (double)(clock() - time) / CLOCKS_PER_SEC);
#endif
    if (result == NULL) {
      ok(ERR_MEM);
      return 1;
    }
#if !speedtest
    wprintf(L"Результат:    \"%ls\"\n", result);
#endif
    free(result); // result = NULL;
    free(line);   // line = NULL;
#if speedtest
    line = readwline(L"");
#else
    line = readwline(L"Введите строку:");
#endif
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
  size_t len = anywcslen(line);

  wchar_t *state = NULL;
  wchar_t *result = malloc((len + 1) * sizeof(wchar_t));

  wchar_t *newline = anywcsdup(line);

  if (newline == NULL || result == NULL)
    return NULL;

  int left = 0;
  int wordlen;
  int right = len - 1;
  wchar_t *word;
  word = anywcstok(newline, DELIM, &state);

  while (word != NULL) {
    wordlen = anywcslen(word);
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

    word = anywcstok(NULL, DELIM, &state);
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
