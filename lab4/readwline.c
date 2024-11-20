#include <stdio.h>
#include <stdlib.h>

#ifdef my_funcs
#include "mywchar.h"
#endif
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

#ifdef my_funcs
      int chunk_len = mywcslen(buf);
#else
      int chunk_len = wcslen(buf);
#endif
      int str_len = len + chunk_len;
      res = realloc(res, (str_len + 1) * sizeof(wchar_t));

#ifdef my_funcs
      mywmemcpy(res + len, buf, chunk_len);
#else
      wmemcpy(res + len, buf, chunk_len);
#endif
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
