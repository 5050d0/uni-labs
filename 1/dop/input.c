#include "misc.h"
#include <stdio.h>
int get_int(int *n) {

  int code;
  int status = -1;
  while (((status != 0) & (status != 3))) {
    code = scanf("%d", n);
    if (getchar() != '\n' && code != EOF)
      code = 0;
    switch (code) {
    case EOF:
      status = 3;
      break;
    case 1:
      status = 0;
      break;
    default:
      printf("Надо ввести целое число!\n");
      scanf("%*[^\n]");
      break;
    }
  }
  return status == 3 ? ERR : OK;
}
int get_size_t(size_t *n) {

  int code;
  int status = -1;
  while (((status != 0) & (status != 3))) {
    code = scanf("%lu", n);
    if (getchar() != '\n' && code != EOF)
      code = 0;
    switch (code) {
    case EOF:
      status = 3;
      break;
    case 1:
      status = 0;
      break;
    default:
      printf("Надо ввести неотрицательное число!\n");
      scanf("%*[^\n]");
      break;
    }
  }
  return status == 3 ? ERR : OK;
}
