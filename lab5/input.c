#include <stdio.h>

int read_int_limited(int *n, int lowerlimit, int upperlimit) {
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
      if ((*n >= lowerlimit) && (*n <= upperlimit)) {
        status = 0;
      } else {
        printf("Надо ввести целое число не меньше %d и не больше %d!\n",
               lowerlimit, upperlimit);
      }
      break;
    default:
      printf("Надо ввести целое число не меньше %d и не больше %d!\n",
             lowerlimit, upperlimit);
      scanf("%*[^\n]");
      break;
    }
  }
  return status;
}
int read_int(int *n) {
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
  return status;
}
