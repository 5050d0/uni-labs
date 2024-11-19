#include <stdlib.h>

void *mymemcpy(void *dest, const void *src, size_t n) {
  char *cdest = (char *)dest;
  char *csrc = (char *)src;
  for (unsigned long int i = 0; i < n; i++) {
    cdest[i] = csrc[i];
  }
  return dest;
}

wchar_t *mywcstok(wchar_t *wcs, const wchar_t *delim, wchar_t **ptr) {
  wchar_t *result = *ptr;
  if (wcs != NULL)
    result = wcs;
  long unsigned int i = 0;
  long unsigned int j;
  long unsigned int z = 0;
  while ((result[i] != L'\0') && (z == 0)) {
    j = 0;
    while ((delim[j] != L'\0') && (delim[j] != result[i])) {
      j += 1;
    }
    if (delim[j] == result[i]) {
      result[i] = L'\0';
      z = 1;
    }

    i += 1;
  }

  result = result + i;

  *ptr = result;
  return *ptr;
}
