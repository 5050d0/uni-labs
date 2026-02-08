#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *myreadline(FILE *f, const char *ps) {
  fprintf(stdout, "%s", ps);
  char buf[128] = {0};
  char *res = NULL;
  size_t len = 0;
  size_t n = 0;

  do {
    n = fscanf(f, "%127[^\n]", buf);
    if (n < 0) {
      if (!res) {
        return NULL;
      }
    } else if (n > 0) {

      size_t chunk_len = strlen(buf);
      size_t str_len = len + chunk_len;
      res = realloc(res, (str_len + 1));

      memcpy(res + len, buf, chunk_len);
      len += chunk_len;
    } else {
      fscanf(f, "%*c");
    }
  } while (n > 0);
  if (len > 0)
    res[len] = '\0';
  else
    res = calloc(1, 1);
  return res;
}
