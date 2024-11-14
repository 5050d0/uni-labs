#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "readwline.h"

#define DELIM L"\t z"

typedef enum { OK = 0, ERR_MEM = 1 } code;

code process(const wchar_t *, wchar_t **);
int main() {
  setlocale(LC_ALL, "");

  wchar_t *line = readwline(L"⚡⚡⚡Введите строку:");
  wchar_t *result;

  while (line != NULL) {
    result = malloc((wcslen(line) + 1) * sizeof(wchar_t));
    if (process(line, &result) != OK) {
      wprintf(L"Ошибка!🤡");
      return 1;
    };
    wprintf(L"\"%ls\"\n", line);
    wprintf(L"\"%ls\"\n", result);
    free(result); // result = NULL;
    free(line);   // line = NULL;

    line = readwline(L"Введите строку:");
  }
  wprintf(L"\n");
  return 0;
}

code process(const wchar_t *line, wchar_t **r) {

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
  result[left - 1] = L'\0';

  result = realloc(result, left * sizeof(wchar_t));
  if (result == NULL)
    return ERR_MEM;
  free(newline);
  *r = result;

  return OK;
}
