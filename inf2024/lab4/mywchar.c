#include <stdlib.h>
#include <wchar.h>

wchar_t *mywmemcpy(wchar_t *, const wchar_t *, size_t);
size_t mywcslen(const wchar_t *);

wchar_t *mywmemcpy(wchar_t *dest, const wchar_t *src, size_t n) {
  for (size_t i = 0; i < n; i++) {
    dest[i] = src[i];
  }
  return dest;
}

wchar_t *mywcstok(wchar_t *wcs, const wchar_t *delim, wchar_t **ptr) {
  wchar_t *str;
  wchar_t *laststart;

  if (wcs != NULL) {
    str = wcs;
    laststart = wcs;
  } else {
    str = *ptr;
    laststart = str;
    if (*ptr == NULL) {
      return NULL;
    }
  }
  char flag = 0;
  char str_i_in_delim;
  char empty = 1;

  size_t j;

  size_t i = 0;
  size_t prev = 1;
  while (str[i] != L'\0') {
    str_i_in_delim = 0;
    j = 0;
    while (delim[j] != L'\0') {
      if (delim[j] == str[i]) {
        str_i_in_delim = 1;
      }
      j++;
    }
    if (str_i_in_delim) {
      if (prev == 1) {
        laststart = str + i;
      } else {
        flag = 1;
        str[i] = L'\0';
        i -= 1; // алг закончился
      }

    } else
      empty = 0;

    prev = str_i_in_delim;
    i++;
  }

  if (flag) {
    *ptr = i + str + 1;
  } else {
    *ptr = NULL;
  }
  if (empty)
    return NULL;
  return laststart;
}
size_t mywcslen(const wchar_t *str) {
  size_t i = 0;
  while (str[i] != L'\0')
    i++;
  return i;
}
wchar_t *mywcsdup(const wchar_t *str) {
  size_t len = mywcslen(str);
  wchar_t *newstr = malloc(sizeof(wchar_t) * (len + 1));
  if (newstr == NULL)
    return NULL;
  mywmemcpy(newstr, str, len);
  newstr[len] = L'\0';
  return newstr;
}
