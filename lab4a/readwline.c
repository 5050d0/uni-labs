#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

wchar_t *readwline(const wchar_t *ps) {
  wprintf(L"%ls", ps);
  wchar_t buf[128] = {0};
  wchar_t *res = NULL;
  int len = 0;
  int n = 0;

  do {
    n = wscanf(L"%127l[^\n]", &buf);
    if (n < 0) {
      if (!res) {
        return NULL;
      }
    } else if (n > 0) {
      int chunk_len = wcslen(buf);
      int str_len = len + chunk_len;
      res = realloc(res, (str_len + 1) * sizeof(wchar_t));
      memcpy(res + len, buf, chunk_len * sizeof(wchar_t));
      len += chunk_len;
    } else {
      wscanf(L"%*c");
    }
  } while (n > 0);
  if (len > 0)
    res[len] = L'\0';
  else
    res = calloc(1, sizeof(wchar_t));
  return res;
}
